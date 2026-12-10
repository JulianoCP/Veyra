$ErrorActionPreference = "Stop"

$projectRoot = (Resolve-Path (Join-Path $PSScriptRoot "../../..")).Path
$project = "veyra-it-" + [guid]::NewGuid().ToString("N")
$apiContainer = "$project-api"

function Invoke-TestCompose 
{
    docker compose -p $project @args

    if ($LASTEXITCODE -ne 0) 
    {
        throw "Failed to execute docker compose $args"
    }
}

Push-Location $projectRoot

try 
{
    Write-Host "Preparing database and migrations..."
    Invoke-TestCompose up -d --wait db
    Invoke-TestCompose run --rm --no-deps migrations

    Write-Host "Initializing API..."
    Invoke-TestCompose build api
    Invoke-TestCompose run -d --no-deps --name $apiContainer -p "127.0.0.1::8080" api

    $binding = docker port $apiContainer 8080/tcp

    if ($LASTEXITCODE -ne 0 -or -not $binding) 
    {
        throw "Cant discover API port."
    }

    $baseUrl = "http://$($binding.Trim())"
    $ready = $false

    for ($attempt = 0; $attempt -lt 30; $attempt++) 
    {
        try 
        {
            $response = Invoke-WebRequest "$baseUrl/ready" -UseBasicParsing -TimeoutSec 2

            if ($response.StatusCode -eq 200) 
            {
                $ready = $true
                break
            }
        }
        catch 
        {
            # Ignore exceptions, we will retry
        }

        Start-Sleep -Seconds 1
    }

    if (-not $ready) 
    {
        throw "API not ready at $baseUrl/ready."
    }

    $entry = @{ player = "Flora"; score = 150 }
    $created = Invoke-WebRequest "$baseUrl/scores" -Method Post -ContentType "application/json" -Body ($entry | ConvertTo-Json) -UseBasicParsing

    if ($created.StatusCode -ne 201) 
    {
        throw "POST /scores returned $($created.StatusCode). Expected: 201."
    }

    $response = Invoke-WebRequest "$baseUrl/leaderboard" -UseBasicParsing
    $scores = @((ConvertFrom-Json -InputObject $response.Content))

    if ($response.StatusCode -ne 200 -or $scores.Count -ne 1) 
    {
        throw "GET /leaderboard should return 200 and one entry. Received: $($response.Content)"
    }

    if ($scores[0].player -cne $entry.player -or $scores[0].score -ne $entry.score) 
    {
        throw "Score different from sent. Received: $($response.Content)"
    }

    Write-Host "PASS: POST /scores returned 201 and GET /leaderboard returned Flora with 150 points."

    $players = @("Luneth", "Ordum", "Asha", "Kiri", "A", "B", "C", "D", "E", "F")
    $points  = @(200,      150,     300,    10,     20,  30,  40,  50,  60,  70)

    for ($i = 0; $i -lt $players.Count; $i++) 
    {
        $body = @{ player = $players[$i]; score = $points[$i] } | ConvertTo-Json
        $created = Invoke-WebRequest "$baseUrl/scores" -Method Post -ContentType "application/json" -Body $body -UseBasicParsing

        if ($created.StatusCode -ne 201) 
        {
            throw "Failed to create score for $($players[$i])."
        }
    }

    $response = Invoke-WebRequest "$baseUrl/leaderboard" -UseBasicParsing
    $ranking = @((ConvertFrom-Json -InputObject $response.Content))
    $expected = @("Asha", "Luneth", "Flora", "Ordum", "F", "E", "D", "C", "B", "A")

    if ($ranking.Count -ne $expected.Count) 
    {
        throw "Expected 10 entries, received $($ranking.Count). API response: $($response.Content)"
    }

    for ($i = 0; $i -lt $expected.Count; $i++) 
    {
        if ($ranking[$i].player -cne $expected[$i]) 
        {
            throw "Position $($i + 1): expected $($expected[$i]), received $($ranking[$i].player)."
        }
    }

    Write-Host "PASS: Leaderboard returned the top 10 in the expected order."
}
catch 
{
    docker compose -p $project logs db
    docker logs $apiContainer 2>$null
    throw
}
finally 
{
    docker rm -f $apiContainer 2>$null
    docker compose -p $project down -v --remove-orphans
    Pop-Location
}