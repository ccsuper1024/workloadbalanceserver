#include "net/EventLoop.h"

#include <sys/epoll.h>
#include <unistd.h>

namespace net
{

EventLoop::EventLoop()
{
    epollFd_ = epoll_create1(0);
}

EventLoop::~EventLoop()
{
    if (epollFd_ >= 0)
    {
        close(epollFd_);
    }
}

bool EventLoop::addFd(int fd, int events)
{
    epoll_event ev;
    ev.data.fd = fd;
    ev.events = events;
    return epoll_ctl(epollFd_, EPOLL_CTL_ADD, fd, &ev) == 0;
}

bool EventLoop::modFd(int fd, int events)
{
    epoll_event ev;
    ev.data.fd = fd;
    ev.events = events;
    return epoll_ctl(epollFd_, EPOLL_CTL_MOD, fd, &ev) == 0;
}

bool EventLoop::delFd(int fd)
{
    return epoll_ctl(epollFd_, EPOLL_CTL_DEL, fd, nullptr) == 0;
}

void EventLoop::setReadCallback(const EventCallback& cb)
{
    readCallback_ = cb;
}

void EventLoop::setWriteCallback(const EventCallback& cb)
{
    writeCallback_ = cb;
}

void EventLoop::loop()
{
    running_ = true;
    const int maxEvents = 64;
    epoll_event events[maxEvents];
    while (running_)
    {
        int n = epoll_wait(epollFd_, events, maxEvents, -1);
        if (n <= 0)
        {
            continue;
        }
        for (int i = 0; i < n; ++i)
        {
            int fd = events[i].data.fd;
            int ev = events[i].events;
            if ((ev & EPOLLIN) && readCallback_)
            {
                readCallback_(fd);
            }
            if ((ev & EPOLLOUT) && writeCallback_)
            {
                writeCallback_(fd);
            }
        }
    }
}

void EventLoop::stop()
{
    running_ = false;
}

} // namespace net

