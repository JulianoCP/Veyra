#include "leaderboard_controller.h"

namespace Veyra::Leaderboard
{
    void LeaderboardController::GetLeaderboard(const drogon::HttpRequestPtr& request, ResponseCallback&& callback)
    {
        const auto scores = Service.GetLeaderboard();
        Json::Value leaderboard(Json::arrayValue);

        for (const ScoreEntry& entry : scores)
        {
            Json::Value item;

            item["player"] = entry.Player;
            item["score"] = entry.Score;

            leaderboard.append(item);
        }

        auto response = drogon::HttpResponse::newHttpJsonResponse(leaderboard);
        response->setStatusCode(drogon::k200OK);

        callback(response);
    }

    void LeaderboardController::SubmitScore(const drogon::HttpRequestPtr& request, ResponseCallback&& callback)
    {
        const auto& body = request->getJsonObject();

        if (!body || !body->isObject() || !(*body)["player"].isString() || !(*body)["score"].isIntegral() || !(*body)["score"].isInt())
        {
            Json::Value error;

            error["error"] = "Invalid request body";

            auto response = drogon::HttpResponse::newHttpJsonResponse(error);
            response->setStatusCode(drogon::k400BadRequest);

            callback(response);
            return;
        }

        ScoreEntry entry;

        entry.Player = (*body)["player"].asString();
        entry.Score = (*body)["score"].asInt();

        if (!Service.SubmitScore(entry))
        {
            Json::Value error;
            error["error"] = "Invalid player name or score";

            auto response = drogon::HttpResponse::newHttpJsonResponse(error);
            response->setStatusCode(drogon::k400BadRequest);

            callback(response);
            return;
        }

        Json::Value result;

        result["player"] = entry.Player;
        result["score"] = entry.Score;

        auto response = drogon::HttpResponse::newHttpJsonResponse(result);
        response->setStatusCode(drogon::k201Created);

        callback(response);
    }
}