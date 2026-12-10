#pragma once

#include "modules/leaderboard/repository/interface_leaderboard_repository.h"
#include <gmock/gmock.h>

namespace Veyra::Leaderboard::Tests
{
    class MockLeaderboardRepository : public ILeaderboardRepository
    {
        public:

            MOCK_METHOD(void, InsertScore,(const ScoreEntry& entry, InsertCallback callback), (const, override));
            MOCK_METHOD(void, GetScores, (int limit, QueryCallback callback), (const, override));

    };
}