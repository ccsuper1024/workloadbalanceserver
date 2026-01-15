#include "client/RequestGenerator.h"

#include <sstream>

namespace client
{

std::string RequestGenerator::makeGetRequest(const std::string& host, const std::string& path)
{
    std::ostringstream ss;
    ss << "GET " << path << " HTTP/1.1\r\n";
    ss << "Host: " << host << "\r\n";
    ss << "Connection: close\r\n";
    ss << "Content-Length: 0\r\n";
    ss << "\r\n";
    return ss.str();
}

} // namespace client

