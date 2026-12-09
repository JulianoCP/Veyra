#pragma once

#include "modules/leaderboard/models/score_entry.h"
#include <drogon/orm/DbClient.h>
#include <functional>
#include <optional>
#include <vector>

namespace Veyra::Leaderboard
{
    class LeaderboardRepository
    {
        private:

            drogon::orm::DbClientPtr Client;

        public:

            using InsertCallback = std::function<void(bool)>;
            using QueryCallback = std::function<void(std::optional<std::vector<ScoreEntry>>)>;

        public:
            
            void InsertScore(const ScoreEntry& entry, InsertCallback callback) const;
            void GetTopScores(int limit, QueryCallback callback) const;
            
        public:

            explicit LeaderboardRepository(drogon::orm::DbClientPtr client);
            
    };
}