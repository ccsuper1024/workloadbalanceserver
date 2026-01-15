#include "server/HttpServer.h"

#include <sys/epoll.h>

#include "net/EventLoop.h"
#include "net/TcpConnection.h"
#include "net/TcpServer.h"
#include "server/BackendPool.h"
#include "server/BackendWorker.h"
#include "server/HttpSession.h"
#include "server/LoadBalancer.h"
#include "util/Logger.h"

namespace server
{

HttpServer::HttpServer()
    : loop_(new net::EventLoop)
    , server_(new net::TcpServer)
    , backendPool_(new BackendPool)
{
}

bool HttpServer::start(int port, int backendCount)
{
    for (int i = 0; i < backendCount; ++i)
    {
        backendPool_->addWorker(std::make_shared<BackendWorker>(i));
    }
    loadBalancer_ = std::make_shared<LoadBalancer>(backendPool_);

    if (!server_->listenOn(port))
    {
        util::Logger::instance().error("listen failed");
        return false;
    }

    loop_->setReadCallback([this](int fd) { onReadable(fd); });

    int listenFd = server_->listenFd();
    loop_->addFd(listenFd, EPOLLIN);

    loop_->loop();
    return true;
}

void HttpServer::onNewConnection(int fd)
{
    auto conn = std::make_shared<net::TcpConnection>(fd);
    conn->setCloseCallback([this](int f) { removeConnection(f); });
    connections_[fd] = conn;
    auto session = std::make_shared<HttpSession>(conn, loadBalancer_);
    sessions_[fd] = session;
    loop_->addFd(fd, EPOLLIN);
}

void HttpServer::removeConnection(int fd)
{
    loop_->delFd(fd);
    sessions_.erase(fd);
    connections_.erase(fd);
    util::Logger::instance().info("Connection removed fd=" + std::to_string(fd));
}

void HttpServer::onReadable(int fd)
{
    if (fd == server_->listenFd())
    {
        int clientFd = server_->acceptClient();
        if (clientFd >= 0)
        {
            onNewConnection(clientFd);
        }
        return;
    }
    auto it = sessions_.find(fd);
    if (it == sessions_.end())
    {
        return;
    }
    it->second->handleReadable();
}

} // namespace server

