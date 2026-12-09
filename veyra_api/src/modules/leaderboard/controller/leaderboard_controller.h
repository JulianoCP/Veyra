#pragma once

#include "modules/leaderboard/service/leaderboard_service.h"
#include <drogon/HttpController.h>
#include <functional>

namespace Veyra::Leaderboard
{
    class LeaderboardController : public drogon::HttpController<LeaderboardController, false>
    {
        private:

            LeaderboardService Service;

        public:

            using ResponseCallback = std::function<void(const drogon::HttpResponsePtr&)>;

        public:

            METHOD_LIST_BEGIN

                ADD_METHOD_TO(LeaderboardController::GetLeaderboard, "/leaderboard", drogon::Get);
                ADD_METHOD_TO(LeaderboardController::SubmitScore, "/scores", drogon::Post);

            METHOD_LIST_END

        public:

            void GetLeaderboard(const drogon::HttpRequestPtr& request, ResponseCallback&& callback);
            void SubmitScore(const drogon::HttpRequestPtr& request, ResponseCallback&& callback);

        private:

            static drogon::HttpResponsePtr CreateErrorResponse(const std::string& message, drogon::HttpStatusCode status);

        public:

            explicit LeaderboardController(LeaderboardService service);

    };
}