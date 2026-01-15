#pragma once

#include <memory>
#include <unordered_map>

#include "net/EventLoop.h"
#include "net/TcpServer.h"
#include "net/TcpConnection.h"

namespace server
{

class LoadBalancer;
class BackendPool;
class HttpSession;

class HttpServer
{
public:
    HttpServer();

    bool start(int port, int backendCount);

private:
    void onNewConnection(int fd);
    void onReadable(int fd);
    void removeConnection(int fd);

    std::unique_ptr<net::EventLoop> loop_;
    std::unique_ptr<net::TcpServer> server_;
    std::unordered_map<int, std::shared_ptr<net::TcpConnection>> connections_;
    std::unordered_map<int, std::shared_ptr<HttpSession>> sessions_;
    std::shared_ptr<BackendPool> backendPool_;
    std::shared_ptr<LoadBalancer> loadBalancer_;
};

} // namespace server
