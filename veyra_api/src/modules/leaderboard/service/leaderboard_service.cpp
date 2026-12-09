#include "leaderboard_service.h"

#include <algorithm>

namespace Veyra::Leaderboard
{
    bool LeaderboardService::SubmitScore(const ScoreEntry& entry)
    {
        if (!IsValidScore(entry))
        {
            return false;
        }

        std::lock_guard<std::mutex> lock(ScoresMutex);

        const auto position = std::find_if(Scores.begin(), Scores.end(),[&entry](const ScoreEntry& existing) {  return existing.Score < entry.Score; } );
        Scores.insert(position, entry);

        if (Scores.size() > MaxEntries)
        {
            Scores.pop_back();
        }

        return true;
    }

    std::vector<ScoreEntry> LeaderboardService::GetLeaderboard()
    {
        std::lock_guard<std::mutex> lock(ScoresMutex);
        return Scores;
    }

    bool LeaderboardService::IsValidScore(const ScoreEntry& entry) const
    {
        if (entry.Score < 0 || entry.Player.empty() || entry.Player.size() > MaxPlayerNameLength || entry.Player.find_first_not_of(" \t\r\n") == std::string::npos)
        {
            return false;
        }

        return true;
    }
}