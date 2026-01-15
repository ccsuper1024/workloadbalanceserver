#include "util/Config.h"

#include <cstdlib>
#include <cstring>

namespace util
{

Config::Config() = default;

void Config::parse(int argc, char** argv)
{
    for (int i = 1; i < argc; ++i)
    {
        const char* arg = argv[i];
        if (arg[0] == '-' && arg[1] == '-')
        {
            if (std::strcmp(arg, "--server-port") == 0 && i + 1 < argc)
            {
                serverPort_ = std::atoi(argv[++i]);
            }
            else if (std::strcmp(arg, "--backend-count") == 0 && i + 1 < argc)
            {
                backendCount_ = std::atoi(argv[++i]);
            }
            else if (std::strcmp(arg, "--client-host") == 0 && i + 1 < argc)
            {
                clientHost_ = argv[++i];
            }
            else if (std::strcmp(arg, "--client-port") == 0 && i + 1 < argc)
            {
                clientPort_ = std::atoi(argv[++i]);
            }
            else if (std::strcmp(arg, "--concurrency") == 0 && i + 1 < argc)
            {
                concurrency_ = std::atoi(argv[++i]);
            }
            else if (std::strcmp(arg, "--requests") == 0 && i + 1 < argc)
            {
                requestsPerThread_ = std::atoi(argv[++i]);
            }
        }
    }
}

int Config::serverPort() const
{
    return serverPort_;
}

int Config::backendCount() const
{
    return backendCount_;
}

const char* Config::clientHost() const
{
    return clientHost_;
}

int Config::clientPort() const
{
    return clientPort_;
}

int Config::concurrency() const
{
    return concurrency_;
}

int Config::requestsPerThread() const
{
    return requestsPerThread_;
}

} // namespace util
