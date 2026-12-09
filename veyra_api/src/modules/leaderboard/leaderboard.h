#pragma once

#include "httplib.h"
#include <mutex>
#include <string>
#include <vector>

struct ScoreEntry
{
    std::string player;
    int score;
};

class Leaderboard
{

public:

    void RegisterRoutes(httplib::Server& server);

private:

    std::mutex ScoresMutex;
    std::vector<ScoreEntry> Scores;

private:

    void OnLeaderboardRequested(const httplib::Request&, httplib::Response& response);
    void OnScoreSubmitted(const httplib::Request& request, httplib::Response& response);

public:

    bool Run(int port);

};