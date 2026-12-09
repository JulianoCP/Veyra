#include "leaderboard_repository.h"
#include "core/database/generated/Scores.h"
#include <drogon/orm/Mapper.h>
#include <iostream>
#include <utility>

namespace Veyra::Leaderboard
{
    using ScoreModel = drogon_model::veyra::Scores;
    using ScoreMapper = drogon::orm::Mapper<ScoreModel>;
    using SortOrder = drogon::orm::SortOrder;

    LeaderboardRepository::LeaderboardRepository(drogon::orm::DbClientPtr client) : Client(std::move(client))
    {
    }

    void LeaderboardRepository::InsertScore(const ScoreEntry& entry, InsertCallback callback) const
    {
        ScoreModel model;
        ScoreMapper mapper(Client);

        model.setPlayer(entry.Player);
        model.setScore(entry.Score);

        mapper.insert(model, [callback](const ScoreModel&)
            {
                callback(true);
            },

            [callback](const drogon::orm::DrogonDbException& error)
            {
                std::cerr << "Failed to insert score: " << error.base().what() << std::endl;
                callback(false);
            }
        );
    }

    void LeaderboardRepository::GetScores(int limit, QueryCallback callback) const
    {
        if (limit <= 0)
        {
            callback(std::vector<ScoreEntry>{});
            return;
        }

        ScoreMapper mapper(Client);

        mapper.orderBy(ScoreModel::Cols::_score, SortOrder::DESC).orderBy(ScoreModel::Cols::_id, SortOrder::ASC).limit(static_cast<std::size_t>(limit)).findAll([callback](const std::vector<ScoreModel>& models)
            {
                std::vector<ScoreEntry> scores;

                scores.reserve(models.size());

                for (const ScoreModel& model : models)
                {
                    ScoreEntry entry;

                    entry.Player = model.getValueOfPlayer();
                    entry.Score = model.getValueOfScore();

                    scores.push_back(std::move(entry));
                }

                callback(std::move(scores));
            },

            [callback](const drogon::orm::DrogonDbException& error)
            {
                std::cerr << "Failed to retrieve scores: " << error.base().what() << std::endl;
                callback(std::nullopt);
            }
        );
    }
}