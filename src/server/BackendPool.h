#pragma once

#include <cstddef>
#include <memory>
#include <vector>

namespace server
{

class BackendWorker;

class BackendPool
{
public:
    BackendPool();

    void addWorker(std::shared_ptr<BackendWorker> worker);
    std::shared_ptr<BackendWorker> acquire(std::size_t index);

private:
    std::vector<std::shared_ptr<BackendWorker>> workers_;
};

} // namespace server

