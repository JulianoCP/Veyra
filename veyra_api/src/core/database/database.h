#pragma once

#include <drogon/orm/DbClient.h>

#include <cstddef>
#include <functional>

namespace Veyra
{
    class Database
    {
        public:

            using HealthCallback = std::function<void(bool)>;

        public:

            drogon::orm::DbClientPtr GetClient() const;

        private:

            static constexpr std::size_t ConnectionCount = 4;
            drogon::orm::DbClientPtr Client;

        public:

            void Initialize();
            void CheckHealth(HealthCallback callback) const;

    };
}