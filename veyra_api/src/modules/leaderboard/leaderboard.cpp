#include "leaderboard.h"
#include "json.hpp"
#include <algorithm>
#include <limits>

using nlohmann::json;

void Leaderboard::RegisterRoutes(httplib::Server& server)
{
    server.Get("/leaderboard", [this](const httplib::Request& request, httplib::Response& response)
    {
        OnLeaderboardRequested(request, response);
    });

    server.Post("/scores", [this](const httplib::Request& request, httplib::Response& response)
    {
        OnScoreSubmitted(request, response);
    });
}

void Leaderboard::OnLeaderboardRequested(const httplib::Request&, httplib::Response& response)
{
    json leaderboard = json::array();

    {
        std::lock_guard<std::mutex> lock(ScoresMutex);

        for (const ScoreEntry& entry : Scores)
        {
            leaderboard.push_back({{"player", entry.player}, {"score", entry.score}});
        }
    }

    response.set_content(leaderboard.dump(), "application/json");
}

void Leaderboard::OnScoreSubmitted(const httplib::Request& request, httplib::Response& response)
{
    const json body = json::parse(request.body, nullptr, false);

    if (!body.is_object() || !body.contains("player") || !body["player"].is_string() || !body.contains("score") || !body["score"].is_number_unsigned())
    {
        response.status = 400;
        response.set_content(R"({"error":"Expected a player name and a non-negative integer score"})", "application/json");

        return;
    }

    const auto player = body["player"].get<std::string>();
    const auto score = body["score"].get<json::number_unsigned_t>();

    if (player.find_first_not_of(" \t\r\n") == std::string::npos || player.size() > 64 || score > std::numeric_limits<int>::max())
    {
        response.status = 400;
        response.set_content(R"({"error":"Invalid player name or score out of range"})","application/json");

        return;
    }

    const ScoreEntry entry{player, static_cast<int>(score)};

    {
        std::lock_guard<std::mutex> lock(ScoresMutex);

        const auto position = std::find_if(Scores.begin(), Scores.end(),
            [&entry](const ScoreEntry& existing)
            {
                return existing.score < entry.score;
            });

        Scores.insert(position, entry);

        if (Scores.size() > 10)
        {
            Scores.pop_back();
        }
    }

    response.status = 201;
    response.set_content(json{{"player", entry.player}, {"score", entry.score}}.dump(), "application/json");
}