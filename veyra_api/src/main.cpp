#include "main.h"
#include <iostream>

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
    httplib::Server requestServer;

    requestServer.Get("/health", OnHealthRequested);
    LeaderboardApi.RegisterRoutes(requestServer);

    std::cout << "Starting Veyra at http://" << Config.Host << ':' << Config.Port << '\n';

    if (!requestServer.listen(Config.Host, Config.Port))
    {
        std::cerr << "Failed to listen on " << Config.Host << ':' << Config.Port << '\n';
        return 1;
    }
    
    return 0;
}

void VeyraApp::OnHealthRequested(const httplib::Request&, httplib::Response& response)
{
    response.set_content("ok", "text/plain");
}