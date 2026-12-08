#include "http_server.h"
#include <iostream>

int main()
{
    constexpr int port = 8080;
    HttpServer server;

    std::cout << "Iniciando servidor em http://127.0.0.1:" << port << "/health\n";

    if (!server.Run(port))
    {
        std::cerr << "Falha ao iniciar o servidor na porta " << port << '\n';
        return 1;
    }

    return 0;
}