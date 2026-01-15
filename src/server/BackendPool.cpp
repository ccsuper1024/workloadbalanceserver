#include "server/BackendPool.h"

#include "server/BackendWorker.h"

namespace server
{

BackendPool::BackendPool() = default;

void BackendPool::addWorker(std::shared_ptr<BackendWorker> worker)
{
    workers_.push_back(std::move(worker));
}

std::shared_ptr<BackendWorker> BackendPool::acquire(std::size_t index)
{
    if (workers_.empty())
    {
        return nullptr;
    }
    index %= workers_.size();
    return workers_[index];
}

} // namespace server

