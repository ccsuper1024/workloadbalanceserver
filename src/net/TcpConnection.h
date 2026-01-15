#pragma once

#include <string>
#include <functional>

namespace net
{

class TcpConnection
{
public:
    using CloseCallback = std::function<void(int)>;

    explicit TcpConnection(int fd);
    ~TcpConnection();

    void setCloseCallback(CloseCallback cb) { closeCallback_ = std::move(cb); }
    int fd() const { return fd_; }
    bool readToBuffer(std::string& buffer);
    void writeFromBuffer(const std::string& data);

private:
    int fd_;
    CloseCallback closeCallback_;
};

} // namespace net

