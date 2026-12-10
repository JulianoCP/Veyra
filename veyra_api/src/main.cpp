#include "main.h"
#include "modules/leaderboard/controller/leaderboard_controller.h"
#include "modules/leaderboard/repository/leaderboard_repository.h"
#include <memory>
#include <utility>
#include <cstdlib>
#include <utility>
#include <iostream>
#include <exception>

int main()
{
    Veyra::VeyraApp veyraApp;
    
    if (!veyraApp.Run())
    {
        std::cerr << "Failed to start Veyra" << std::endl;
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}

bool Veyra::VeyraApp::Run()
{
    try
    {
        InitializeConfig();
        InitializeModules();
        RegisterRoutes();

        std::cout << "Starting Veyra at http://" << Config.Host << ":" << Config.Port << std::endl;
        drogon::app().addListener(Config.Host, Config.Port).run();

        return true;
    }
    catch (const std::exception& exception)
    {
        std::cerr << "Error initializing configuration: " << exception.what() << std::endl;
        return false;
    }
}

void Veyra::VeyraApp::InitializeConfig()
{
    if (const char* host = std::getenv("VEYRA_HOST")) { Config.Host = host; }  
    if (const char* port = std::getenv("VEYRA_PORT")) { Config.Port = std::atoi(port); }

    DatabaseClient.Initialize();
}

void Veyra::VeyraApp::InitializeModules()
{
    auto repository = std::make_shared<Veyra::Leaderboard::LeaderboardRepository>(DatabaseClient.GetClient());
    Veyra::Leaderboard::LeaderboardService service(std::move(repository));

    auto controller = std::make_shared<Veyra::Leaderboard::LeaderboardController>(std::move(service));
    drogon::app().registerController(controller);
}

void Veyra::VeyraApp::RegisterRoutes()
{
    drogon::app().registerHandler("/health", &Veyra::VeyraApp::OnHealthRequested, {drogon::Get});
    drogon::app().registerHandler("/ready", [this](const drogon::HttpRequestPtr& request, ResponseCallback&& callback) { OnReadyRequested(request, std::move(callback)); }, {drogon::Get});
}

void Veyra::VeyraApp::OnHealthRequested(const drogon::HttpRequestPtr&, std::function<void(const drogon::HttpResponsePtr&)>&& callback)
{
    auto response = drogon::HttpResponse::newHttpResponse();

    response->setStatusCode(drogon::k200OK);
    response->setContentTypeCode(drogon::CT_TEXT_PLAIN);
    response->setBody("ok");

    callback(response);
}

void Veyra::VeyraApp::OnReadyRequested( const drogon::HttpRequestPtr&, ResponseCallback&& callback)
{
    DatabaseClient.CheckHealth([callback = std::move(callback)](bool success)
        {
            auto response = drogon::HttpResponse::newHttpResponse();
            response->setContentTypeCode(drogon::CT_TEXT_PLAIN);

            if (success)
            {
                response->setStatusCode(drogon::k200OK);
                response->setBody("ready");
            }
            else
            {
                response->setStatusCode(drogon::k503ServiceUnavailable);
                response->setBody("Database unavailable");
            }

            callback(response);
        }
    );
}