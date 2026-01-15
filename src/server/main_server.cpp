#include "server/HttpServer.h"
#include "util/Config.h"
#include "util/Logger.h"

int main(int argc, char** argv)
{
    util::Config config;
    config.parse(argc, argv);
    int port = config.serverPort();
    int backendCount = config.backendCount();
    server::HttpServer server;
    if (!server.start(port, backendCount))
    {
        util::Logger::instance().error("server start failed");
        return 1;
    }
    return 0;
}

