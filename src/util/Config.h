#pragma once

namespace util
{

class Config
{
public:
    Config();

    void parse(int argc, char** argv);

    int serverPort() const;
    int backendCount() const;
    const char* clientHost() const;
    int clientPort() const;
    int concurrency() const;
    int requestsPerThread() const;

private:
    int serverPort_{8080};
    int backendCount_{3};
    const char* clientHost_{"127.0.0.1"};
    int clientPort_{8080};
    int concurrency_{1};
    int requestsPerThread_{1};
};

} // namespace util

