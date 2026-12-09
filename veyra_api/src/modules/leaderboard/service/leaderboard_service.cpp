#include "leaderboard_service.h"

#include <utility>

namespace Veyra::Leaderboard
{
    LeaderboardService::LeaderboardService(LeaderboardRepository repository) : Repository(std::move(repository))
    {
    }

    void LeaderboardService::SubmitScore(const ScoreEntry& entry, SubmitCallback callback) const
    {
        if (!IsValidScore(entry))
        {
            callback(SubmitResult::Invalid);
            return;
        }

        Repository.InsertScore(entry, [callback = std::move(callback)](bool success)
            {
                if (success)
                {
                    callback(SubmitResult::Success);
                }
                else
                {
                    callback(SubmitResult::DatabaseError);
                }
            }
        );
    }

    void LeaderboardService::GetLeaderboard(QueryCallback callback) const
    {
        Repository.GetTopScores(MaxEntries, std::move(callback));
    }

    bool LeaderboardService::IsValidScore(const ScoreEntry& entry) const
    {
        if (entry.Score < 0 || entry.Player.empty() || entry.Player.size() > MaxPlayerNameLength || entry.Player.find_first_not_of(" \t\r\n") == std::string::npos || entry.Player.find('\0') != std::string::npos)
        {
            return false;
        }

        return true;
    }
}