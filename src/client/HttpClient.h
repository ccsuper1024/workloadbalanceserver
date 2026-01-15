#pragma once

#include <string>

namespace client
{

class HttpClient
{
public:
    HttpClient(const std::string& host, int port);

    bool sendRawRequest(const std::string& request, std::string& response);

private:
    std::string host_;
    int port_;
};

} // namespace client

