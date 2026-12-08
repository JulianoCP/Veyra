#pragma once

#include "httplib.h"

class HttpServer
{
public:

    bool Run(int port);

private:

    static void OnHealthRequested(const httplib::Request&, httplib::Response& response);
    static void OnLeaderboardRequested(const httplib::Request&, httplib::Response& response);
    
};