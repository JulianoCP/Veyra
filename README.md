# Veyra

Veyra is a C++ game backend built with Drogon and PostgreSQL. Its first module is a persistent leaderboard. Players can submit scores and retrieve the ten highest submissions through a JSON API.

Each submission gets its own row, so a player can appear more than once. Higher scores rank first. Ties are resolved by ascending submission ID.

## Run locally

Install Git and Docker with Compose v2. The Docker build compiles the API with CMake, so you can run it without installing a C++ toolchain on your host.

~~~sh
git clone https://github.com/JulianoCP/Veyra.git
cd Veyra
~~~

Create a file named `.env` in the repository root. Replace the placeholder with a local password and keep the file out of Git.

~~~dotenv
POSTGRES_PASSWORD=replace_with_a_local_password
~~~

Start the stack from the repository root.

~~~sh
docker compose up -d --build
docker compose ps -a
~~~

Compose waits for PostgreSQL to become healthy, runs the Flyway migrations, then starts the API. The `migrations` container should exit with code 0. If the API does not start, check `docker compose logs migrations api`.

## Try the API

The default base URL is `http://127.0.0.1:8081`. Run these commands in PowerShell against a fresh database.

~~~powershell
$baseUrl = "http://127.0.0.1:8081"
Invoke-RestMethod "$baseUrl/ready"

Invoke-RestMethod "$baseUrl/scores" -Method Post -ContentType "application/json" -Body '{"player":"Flora","score":9500}'
Invoke-RestMethod "$baseUrl/scores" -Method Post -ContentType "application/json" -Body '{"player":"Luneth","score":12000}'

(Invoke-WebRequest "$baseUrl/leaderboard" -UseBasicParsing).Content
~~~

The leaderboard returns Luneth first even though Flora submitted first.

~~~json
[
  { "player": "Luneth", "score": 12000 },
  { "player": "Flora", "score": 9500 }
]
~~~

Run `docker compose down` to stop the stack. The PostgreSQL volume persists across restarts. Run `docker compose up -d` and request the leaderboard again to verify that the scores are still there.

## HTTP endpoints

| Method | Path | Expected result |
| --- | --- | --- |
| GET | `/health` | `200 ok` when the HTTP server responds |
| GET | `/ready` | `200 ready` if the database check passes, otherwise `503` |
| POST | `/scores` | `201` with the accepted player and score, or `400` for invalid input |
| GET | `/leaderboard` | `200` with up to ten entries, or `[]` when empty |

Send scores as `application/json`. The player name must contain a non-whitespace character, contain no null bytes and fit within 64 bytes. The score must be an integer from 0 to 2,147,483,647. A failed database operation returns `500` on either leaderboard endpoint.

**Scope:** This learning project accepts client-reported scores. A competitive game would need authentication and a way to verify submissions before trusting the ranking.

## Architecture

Veyra runs as a single API process organized by feature. The application wires dependencies through constructors at startup. Follow a submission through [the leaderboard module](veyra_api/src/modules/leaderboard) in this order.

| Component | Responsibility |
| --- | --- |
| [Controller](veyra_api/src/modules/leaderboard/controller) | Reads the HTTP request, checks JSON types and maps results to HTTP responses. |
| [Service](veyra_api/src/modules/leaderboard/service) | Validates player names and scores and sets the ranking limit. |
| [Repository](veyra_api/src/modules/leaderboard/repository) | Uses Drogon's asynchronous ORM to insert and query scores in PostgreSQL. |

The module exchanges `ScoreEntry` values. The repository maps them to and from the generated `Scores` model, keeping database details out of the service. For example, changing the ranking limit belongs in the service, while changing the query order belongs in the repository.

## Database evolution

Flyway applies versioned SQL migrations and records which versions have run.

| Version | Change |
| --- | --- |
| V01 | Create the `scores` table with a non-negative score constraint |
| V02 | Add an index matching `score DESC, id ASC` |
| V03 | Add `created_at` with a database-generated timestamp |

Add a new migration for each schema change. Keep previously applied migrations intact. When mapped columns change, regenerate the Drogon models from the updated database and review the generated diff.

## Running the tests

### Unit tests

Open the repository in the VS Code Dev Container. From the repository root, run:

```bash
cd veyra_api
cmake -S . -B build-dev -DCMAKE_BUILD_TYPE=Debug -DBUILD_TESTING=ON
cmake --build build-dev --target veyra_unit_tests --parallel
ctest --test-dir build-dev --output-on-failure
```

The GoogleTest suite exercises the leaderboard service with a GoogleMock repository. It runs without starting the API or PostgreSQL.

| Scenario | Expected behavior |
| --- | --- |
| Negative score | Reject the score without calling the repository. |
| Zero score | Submit the entry once and report success when the repository saves it. |
| Insert failure | Report a database error to the caller. |
| Empty leaderboard | Request ten entries and return an empty result list. |
| Query failure | Notify the caller of the failure exactly once. |

### Integration tests

With Docker Desktop running and the root `.env` configured as described above, open **Windows PowerShell** at the repository root and run:

```powershell
powershell.exe -NoProfile -ExecutionPolicy RemoteSigned -File ".\veyra_api\tests\integration\leaderboard.ps1"
```

The script starts PostgreSQL in a separate Compose project, applies the Flyway migrations to an empty database, builds the API and waits for `/ready` on a dynamically assigned local port. It checks two scenarios over HTTP:

1. **Submit and retrieve a score.** Posting Flora’s score of 150 returns HTTP 201. Reading the leaderboard returns HTTP 200 with that player and score.
2. **Rank eleven submissions.** The leaderboard returns exactly ten entries in descending score order. Flora appears before Ordum when both have 150 points because her submission has the lower ID. The lowest score is excluded.

A successful run prints two `PASS` messages. The script then removes the test containers, volume and network.
