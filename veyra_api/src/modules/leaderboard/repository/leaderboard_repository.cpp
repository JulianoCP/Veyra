#include "leaderboard_repository.h"

#include <iostream>
#include <utility>

namespace Veyra::Leaderboard
{
    LeaderboardRepository::LeaderboardRepository(drogon::orm::DbClientPtr client) : Client(std::move(client))
    {
    }

    void LeaderboardRepository::InsertScore(const ScoreEntry& entry, InsertCallback callback) const
    {
        Client->execSqlAsync(
            "INSERT INTO scores (player, score) "
            "VALUES ($1, $2)",

            [callback](const drogon::orm::Result& result)
            {
                callback(result.affectedRows() == 1);
            },

            [callback](const drogon::orm::DrogonDbException& error)
            {
                std::cerr << "Failed to insert score: " << error.base().what() << std::endl;
                callback(false);
            },

            entry.Player,
            entry.Score
        );
    }

    void LeaderboardRepository::GetTopScores(int limit, QueryCallback callback) const
    {
        Client->execSqlAsync(
            "SELECT player, score FROM scores "
            "ORDER BY score DESC, id ASC "
            "LIMIT $1::integer",

            [callback](const drogon::orm::Result& result)
            {
                std::vector<ScoreEntry> scores;
                scores.reserve(result.size());

                for (const auto& row : result)
                {
                    ScoreEntry entry;

                    entry.Player = row["player"].as<std::string>();
                    entry.Score = row["score"].as<int>();

                    scores.push_back(std::move(entry));
                }

                callback(std::move(scores));
            },

            [callback](const drogon::orm::DrogonDbException& error)
            {
                std::cerr << "Failed to retrieve scores: " << error.base().what() << std::endl;
                callback(std::nullopt);
            },

            limit
        );
    }
}