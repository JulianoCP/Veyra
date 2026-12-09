#include "main.h"
#include <cstdlib>
#include <iostream>
#include <exception>

int main()
{
    VeyraApp veyraApp;
    
    if (!veyraApp.Run())
    {
        std::cerr << "Failed to start Veyra\n";
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}

bool VeyraApp::Run()
{
    try
    {
        InitializeConfig();
        RegisterRoutes();

        std::cout << "Starting Veyra at http://" << Config.Host << ":" << Config.Port << std::endl;
        drogon::app().addListener(Config.Host, Config.Port).run();

        return EXIT_SUCCESS;
    }
    catch (const std::exception& exception)
    {
        std::cerr << "Error initializing configuration: " << exception.what() << '\n';
        return EXIT_FAILURE;
    }
}

void VeyraApp::InitializeConfig()
{
    if (const char* host = std::getenv("VEYRA_HOST")) { Config.Host = host; }  
    if (const char* port = std::getenv("VEYRA_PORT")) { Config.Port = std::atoi(port); }
}

void VeyraApp::RegisterRoutes()
{
    drogon::app().registerHandler("/health", &VeyraApp::OnHealthRequested, {drogon::Get});
}

void VeyraApp::OnHealthRequested(const drogon::HttpRequestPtr&, std::function<void(const drogon::HttpResponsePtr&)>&& callback)
{
    auto response = drogon::HttpResponse::newHttpResponse();

    response->setStatusCode(drogon::k200OK);
    response->setContentTypeCode(drogon::CT_TEXT_PLAIN);
    response->setBody("ok");

    callback(response);
}