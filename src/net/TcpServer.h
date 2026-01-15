#pragma once

#include <functional>

namespace net
{

class TcpServer
{
public:
    using NewConnectionCallback = std::function<void(int)>;

    TcpServer();
    ~TcpServer();

    bool listenOn(int port);
    void setNewConnectionCallback(const NewConnectionCallback& cb);
    int acceptClient();
    int listenFd() const;

private:
    int listenFd_{-1};
    NewConnectionCallback newConnectionCallback_;
};

} // namespace net

