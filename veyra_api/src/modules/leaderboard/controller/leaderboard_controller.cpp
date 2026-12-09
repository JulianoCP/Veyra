#include "leaderboard_controller.h"

#include <utility>

namespace Veyra::Leaderboard
{
    LeaderboardController::LeaderboardController(LeaderboardService service) : Service(std::move(service))
    {
    }

    void LeaderboardController::initPathRouting()
    {
        ADD_METHOD_TO(LeaderboardController::SubmitScore, "/scores", drogon::Post);
        ADD_METHOD_TO(LeaderboardController::GetLeaderboard, "/leaderboard", drogon::Get);
    }

    drogon::HttpResponsePtr LeaderboardController::CreateErrorResponse(const std::string& message, drogon::HttpStatusCode status)
    {
        Json::Value body;
        body["error"] = message;

        auto response = drogon::HttpResponse::newHttpJsonResponse(body);
        response->setStatusCode(status);

        return response;
    }

    void LeaderboardController::GetLeaderboard(const drogon::HttpRequestPtr&, ResponseCallback&& callback)
    {
        Service.GetLeaderboard([callback = std::move(callback)](std::optional<std::vector<ScoreEntry>> scores)
            {
                if (!scores.has_value())
                {
                    callback(CreateErrorResponse("Failed to retrieve leaderboard", drogon::k500InternalServerError));
                    return;
                }

                Json::Value leaderboard(Json::arrayValue);

                for (const ScoreEntry& entry : *scores)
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
        );
    }

    void LeaderboardController::SubmitScore(const drogon::HttpRequestPtr& request, ResponseCallback&& callback)
    {
        const auto& body = request->getJsonObject();

        if (!body || !body->isObject() || !(*body)["player"].isString() || !(*body)["score"].isIntegral() || !(*body)["score"].isInt())
        {
            callback(CreateErrorResponse("Invalid request body", drogon::k400BadRequest));
            return;
        }

        ScoreEntry entry;

        entry.Player = (*body)["player"].asString();
        entry.Score = (*body)["score"].asInt();

        Service.SubmitScore(entry, [callback = std::move(callback), entry](SubmitResult result)
            {
                if (result == SubmitResult::Invalid)
                {
                    callback(CreateErrorResponse("Invalid player name or score", drogon::k400BadRequest));
                    return;
                }

                if (result == SubmitResult::DatabaseError)
                {
                    callback(CreateErrorResponse( "Failed to save score", drogon::k500InternalServerError));
                    return;
                }

                Json::Value body;

                body["player"] = entry.Player;
                body["score"] = entry.Score;

                auto response = drogon::HttpResponse::newHttpJsonResponse(body);
                response->setStatusCode(drogon::k201Created);

                callback(response);
            }
        );
    }
}