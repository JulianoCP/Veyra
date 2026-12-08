#include "main.h"
#include <iostream>
#include <cstdlib>

int main()
{
    VeyraApp veyraApp;
    
    if (!veyraApp.Run())
    {
        std::cerr << "Failed to start Veyra\n";
        return 1;
    }

    return 0;
}

bool VeyraApp::Run()
{
    LoadVariables();
    InitRequestServer();

    std::cout << "Starting Veyra at http://" << Config.Host << ':' << Config.Port << '\n';

    if (!RequestServer.listen(Config.Host, Config.Port))
    {
        std::cerr << "Failed to listen on " << Config.Host << ':' << Config.Port << '\n';
        return 1;
    }
    
    return 0;
}

void VeyraApp::LoadVariables()
{
    if (const char* host = std::getenv("VEYRA_HOST"))
    {
        Config.Host = host;
    }
}

void VeyraApp::InitRequestServer()
{
    RequestServer.Get("/health", OnHealthRequested);
    LeaderboardApi.RegisterRoutes(RequestServer);
}

void VeyraApp::OnHealthRequested(const httplib::Request&, httplib::Response& response)
{
    response.set_content("ok", "text/plain");
}