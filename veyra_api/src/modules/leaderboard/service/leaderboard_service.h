#pragma once

#include "modules/leaderboard/models/score_entry.h"
#include <cstddef>
#include <mutex>
#include <vector>

namespace Veyra::Leaderboard
{
    class LeaderboardService
    {
        private:

            static constexpr std::size_t MaxEntries = 10;
            static constexpr std::size_t MaxPlayerNameLength = 64;

        private:

            std::mutex ScoresMutex;
            std::vector<Leaderboard::ScoreEntry> Scores;

        public:

            bool SubmitScore(const Leaderboard::ScoreEntry& entry);
            std::vector<Leaderboard::ScoreEntry> GetLeaderboard();

        private:

            bool IsValidScore(const Leaderboard::ScoreEntry& entry) const;

    };
}