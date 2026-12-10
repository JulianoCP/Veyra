
#include "mocks/mock_leaderboard_repository.h"
#include "modules/leaderboard/service/leaderboard_service.h"
#include <gtest/gtest.h>
#include <memory>
#include <vector>
#include <utility>
#include <optional>

namespace Veyra::Leaderboard::Tests
{
    TEST(LeaderboardServiceTest, RejectsNegativeScoreWithoutSaving)
    {
        auto repository = std::make_shared<MockLeaderboardRepository>();
        LeaderboardService service(repository);

        EXPECT_CALL(*repository, InsertScore(testing::_, testing::_)).Times(0);

        std::optional<SubmitResult> result;
        service.SubmitScore(ScoreEntry{"Juliano", -10}, [&result](SubmitResult value) { result = value; });

        ASSERT_TRUE(result.has_value());
        EXPECT_EQ(*result, SubmitResult::Invalid);
    }

    TEST(LeaderboardServiceTest, AcceptsZeroScoreAndSavesItOnce)
    {
        auto repository = std::make_shared<MockLeaderboardRepository>();
        LeaderboardService service(repository);

        EXPECT_CALL(*repository, InsertScore(testing::_, testing::_)).WillOnce([](const ScoreEntry& entry, ILeaderboardRepository::InsertCallback callback)
        {
            EXPECT_EQ(entry.Player, "Juliano");
            EXPECT_EQ(entry.Score, 0);
            callback(true);
        });

        std::optional<SubmitResult> result;
        service.SubmitScore(ScoreEntry{"Juliano", 0}, [&result](SubmitResult value) { result = value; });

        ASSERT_TRUE(result.has_value());
        EXPECT_EQ(*result, SubmitResult::Success);
    }

    TEST(LeaderboardServiceTest, ReturnsDatabaseErrorWhenInsertFails)
    {
        auto repository = std::make_shared<MockLeaderboardRepository>();
        LeaderboardService service(repository);

        EXPECT_CALL(*repository, InsertScore(testing::_, testing::_)).WillOnce([](const ScoreEntry&, ILeaderboardRepository::InsertCallback callback)
        {
            callback(false);
        });

        std::optional<SubmitResult> result;
        service.SubmitScore(ScoreEntry{"Juliano", 150}, [&result](SubmitResult value) { result = value; });

        ASSERT_TRUE(result.has_value());
        EXPECT_EQ(*result, SubmitResult::DatabaseError);
    }

    TEST(LeaderboardServiceTest, RequestsTenScoresAndReturnsEmptyLeaderboard)
    {
        auto repository = std::make_shared<MockLeaderboardRepository>();
        LeaderboardService service(repository);

        EXPECT_CALL(*repository, GetScores(10, testing::_)).WillOnce([](int, ILeaderboardRepository::QueryCallback callback)
        {
            callback(std::vector<ScoreEntry>{});
        });

        std::optional<std::vector<ScoreEntry>> result;
        service.GetLeaderboard([&result](std::optional<std::vector<ScoreEntry>> scores) { result = std::move(scores); });

        ASSERT_TRUE(result.has_value());
        EXPECT_TRUE(result->empty());
    }

    TEST(LeaderboardServiceTest, ReportsFailureWhenScoreQueryFails)
    {
        auto repository = std::make_shared<MockLeaderboardRepository>();
        LeaderboardService service(repository);

        EXPECT_CALL(*repository, GetScores(10, testing::_)).WillOnce([](int, ILeaderboardRepository::QueryCallback callback)
        {
            callback(std::nullopt);
        });

        int callbackCount = 0;
        service.GetLeaderboard([&callbackCount](std::optional<std::vector<ScoreEntry>> scores) { ++callbackCount; EXPECT_FALSE(scores.has_value()); });

        EXPECT_EQ(callbackCount, 1);
    }
}