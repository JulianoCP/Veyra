#pragma once

#include "httplib.h"
#include "modules/leaderboard/leaderboard.h"
#include <string>

struct ServerConfig
{
    std::string Host = "127.0.0.1";
    int Port = 8080;
};

class VeyraApp
{

public:

    ServerConfig Config;
    Leaderboard LeaderboardApi;
    
private:

    httplib::Server RequestServer;

public:

    bool Run();

private:

    static void OnHealthRequested(const httplib::Request&, httplib::Response& response);

private:

    void LoadVariables();
    void InitRequestServer();

};