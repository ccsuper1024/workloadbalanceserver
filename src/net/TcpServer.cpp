#include "net/TcpServer.h"

#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

namespace net
{

TcpServer::TcpServer() = default;

TcpServer::~TcpServer()
{
    if (listenFd_ >= 0)
    {
        close(listenFd_);
    }
}

bool TcpServer::listenOn(int port)
{
    listenFd_ = ::socket(AF_INET, SOCK_STREAM, 0);
    if (listenFd_ < 0)
    {
        return false;
    }
    int yes = 1;
    setsockopt(listenFd_, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes));
    sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(static_cast<uint16_t>(port));
    if (bind(listenFd_, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) < 0)
    {
        return false;
    }
    if (listen(listenFd_, 128) < 0)
    {
        return false;
    }
    return true;
}

void TcpServer::setNewConnectionCallback(const NewConnectionCallback& cb)
{
    newConnectionCallback_ = cb;
}

int TcpServer::acceptClient()
{
    int fd = ::accept(listenFd_, nullptr, nullptr);
    if (fd >= 0 && newConnectionCallback_)
    {
        newConnectionCallback_(fd);
    }
    return fd;
}

int TcpServer::listenFd() const
{
    return listenFd_;
}

} // namespace net

