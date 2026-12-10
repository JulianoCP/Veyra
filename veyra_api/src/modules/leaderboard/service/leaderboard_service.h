#pragma once

#include "modules/leaderboard/repository/interface_leaderboard_repository.h"
#include <cstddef>
#include <functional>
#include <memory>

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

            std::shared_ptr<ILeaderboardRepository> Repository;
            static constexpr int MaxEntries = 10;
            static constexpr std::size_t MaxPlayerNameLength = 64;

        public:

            using SubmitCallback = std::function<void(SubmitResult)>;
            using QueryCallback = ILeaderboardRepository::QueryCallback;

        public:

            void SubmitScore(const ScoreEntry& entry, SubmitCallback callback) const;
            void GetLeaderboard(QueryCallback callback) const;

        private:

            bool IsValidScore(const ScoreEntry& entry) const;
        
        public:
        
            explicit LeaderboardService(std::shared_ptr<ILeaderboardRepository> repository);

    };
}