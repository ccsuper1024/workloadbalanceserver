#include "client/HttpClient.h"

#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

namespace client
{

HttpClient::HttpClient(const std::string& host, int port)
    : host_(host)
    , port_(port)
{
}

bool HttpClient::sendRawRequest(const std::string& request, std::string& response)
{
    int fd = ::socket(AF_INET, SOCK_STREAM, 0);
    if (fd < 0)
    {
        return false;
    }
    sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(static_cast<uint16_t>(port_));
    if (inet_pton(AF_INET, host_.c_str(), &addr.sin_addr) <= 0)
    {
        close(fd);
        return false;
    }
    if (connect(fd, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) < 0)
    {
        close(fd);
        return false;
    }
    ssize_t n = ::send(fd, request.data(), request.size(), 0);
    if (n <= 0)
    {
        close(fd);
        return false;
    }
    char buf[4096];
    response.clear();
    while (true)
    {
        n = ::recv(fd, buf, sizeof(buf), 0);
        if (n <= 0)
        {
            break;
        }
        response.append(buf, static_cast<std::size_t>(n));
        if (n < static_cast<ssize_t>(sizeof(buf)))
        {
            break;
        }
    }
    close(fd);
    return true;
}

} // namespace client

