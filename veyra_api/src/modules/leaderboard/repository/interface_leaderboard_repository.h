#pragma once

#include "modules/leaderboard/models/score_entry.h"

#include <functional>
#include <optional>
#include <vector>

namespace Veyra::Leaderboard
{
    class ILeaderboardRepository
    {
        public:

            using InsertCallback = std::function<void(bool)>;
            using QueryCallback = std::function<void(std::optional<std::vector<ScoreEntry>>)>;

        public:

            virtual void InsertScore(const ScoreEntry& entry, InsertCallback callback) const = 0;
            virtual void GetScores(int limit, QueryCallback callback) const = 0;

        public:
        
            virtual ~ILeaderboardRepository() = default;
        
    };
}