#include "database.h"

namespace Veyra
{
    void Database::Initialize()
    {
        Client = drogon::orm::DbClient::newPgClient("connect_timeout=5", ConnectionCount);
    }

    void Database::CheckHealth(HealthCallback callback) const
    {
        if (!Client)
        {
            callback(false);
            return;
        }

        Client->execSqlAsync(
            "SELECT 1",

            [callback](const drogon::orm::Result& result)
            {
                callback(result.size() == 1);
            },

            [callback](const drogon::orm::DrogonDbException&)
            {
                callback(false);
            }
        );
    }

    drogon::orm::DbClientPtr Database::GetClient() const
    {
        return Client;
    }
}