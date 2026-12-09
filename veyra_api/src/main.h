#pragma once

#include <drogon/drogon.h>
#include <functional>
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

public:

    bool Run();

private:

    static void OnHealthRequested(const drogon::HttpRequestPtr& request, std::function<void(const drogon::HttpResponsePtr&)>&& callback);

private:

    void RegisterRoutes();
    void InitializeConfig();

};