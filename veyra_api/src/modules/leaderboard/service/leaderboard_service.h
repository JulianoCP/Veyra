#pragma once

#include "modules/leaderboard/repository/leaderboard_repository.h"
#include <cstddef>
#include <functional>

namespace Veyra::Leaderboard
{
    enum class SubmitResult
    {
        Success,
        Invalid,
        DatabaseError
    };

    class LeaderboardService
    {
        private:

            LeaderboardRepository Repository;
            static constexpr int MaxEntries = 10;
            static constexpr std::size_t MaxPlayerNameLength = 64;

        public:

            using SubmitCallback = std::function<void(SubmitResult)>;
            using QueryCallback = LeaderboardRepository::QueryCallback;

        public:

            void SubmitScore(const ScoreEntry& entry, SubmitCallback callback) const;
            void GetLeaderboard(QueryCallback callback) const;

        private:

            bool IsValidScore(const ScoreEntry& entry) const;
        
        public:
        
            explicit LeaderboardService(LeaderboardRepository repository);

    };
}