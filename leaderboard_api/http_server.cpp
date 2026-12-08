#include "http_server.h"

bool HttpServer::Run(int port)
{
    httplib::Server server;

    server.Get("/health", OnHealthRequested);
    server.Get("/leaderboard", OnLeaderboardRequested);

    return server.listen("127.0.0.1", port);
}

void HttpServer::OnHealthRequested(const httplib::Request&, httplib::Response& response)
{
    response.set_content("ok", "text/plain");
}

void HttpServer::OnLeaderboardRequested(const httplib::Request&, httplib::Response& response)
{
    const char* leaderboard = R"([
        {"player": "Flora", "score": 1500},
        {"player": "Luneth", "score": 900}
    ])";

    response.set_content(leaderboard, "application/json");
}