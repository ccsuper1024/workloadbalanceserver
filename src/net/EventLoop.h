#pragma once

#include <functional>
#include <unordered_map>

namespace net
{

class EventLoop
{
public:
    using EventCallback = std::function<void(int)>;

    EventLoop();
    ~EventLoop();

    bool addFd(int fd, int events);
    bool modFd(int fd, int events);
    bool delFd(int fd);

    void setReadCallback(const EventCallback& cb);
    void setWriteCallback(const EventCallback& cb);

    void loop();
    void stop();

private:
    int epollFd_{-1};
    bool running_{false};
    EventCallback readCallback_;
    EventCallback writeCallback_;
};

} // namespace net

