#pragma once

#include "core/database/database.h"
#include <drogon/drogon.h>
#include <functional>
#include <string>

namespace Veyra
{
    struct ServerConfig
    {
        std::string Host = "127.0.0.1";
        int Port = 8080;
    };

    class VeyraApp
    {
        public:
        
            ServerConfig Config;
            Veyra::Database DatabaseClient;

        public:

            using ResponseCallback = std::function<void(const drogon::HttpResponsePtr&)>;

        public:

            bool Run();

         private:
            
            void RegisterRoutes();
            void InitializeConfig();
            void InitializeModules();

         private:

            static void OnHealthRequested(const drogon::HttpRequestPtr& request, std::function<void(const drogon::HttpResponsePtr&)>&& callback);
            void OnReadyRequested(const drogon::HttpRequestPtr& request, ResponseCallback&& callback);

    };
}