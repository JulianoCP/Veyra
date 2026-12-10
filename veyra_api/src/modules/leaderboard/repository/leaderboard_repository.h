#pragma once

#include "interface_leaderboard_repository.h"
#include <drogon/orm/DbClient.h>

namespace Veyra::Leaderboard
{
    class LeaderboardRepository final : public ILeaderboardRepository
    {
        private:

            drogon::orm::DbClientPtr Client;

        public:

            void InsertScore(const ScoreEntry& entry, InsertCallback callback) const override;
            void GetScores(int limit, QueryCallback callback) const override;
        
        public:

            explicit LeaderboardRepository(drogon::orm::DbClientPtr client);
    };
}