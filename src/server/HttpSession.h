#pragma once

#include <memory>
#include <string>

namespace http
{
class HttpParser;
class HttpRequest;
}

namespace net
{
class TcpConnection;
}

namespace server
{

class LoadBalancer;

class HttpSession
{
public:
    HttpSession(std::shared_ptr<net::TcpConnection> connection, std::shared_ptr<LoadBalancer> loadBalancer);

    void handleReadable();

private:
    std::shared_ptr<net::TcpConnection> connection_;
    std::shared_ptr<LoadBalancer> loadBalancer_;
    std::string buffer_;
};

} // namespace server

