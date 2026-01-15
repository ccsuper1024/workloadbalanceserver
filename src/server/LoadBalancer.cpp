#include "server/LoadBalancer.h"

#include "http/HttpRequest.h"
#include "http/HttpResponse.h"
#include "server/BackendPool.h"
#include "server/BackendWorker.h"

namespace server
{

LoadBalancer::LoadBalancer(std::shared_ptr<BackendPool> pool)
    : pool_(std::move(pool))
{
}

http::HttpResponse LoadBalancer::dispatch(const http::HttpRequest& request)
{
    auto worker = pool_->acquire(nextIndex_);
    http::HttpResponse response = worker->handleRequest(request);
    ++nextIndex_;
    return response;
}

} // namespace server

