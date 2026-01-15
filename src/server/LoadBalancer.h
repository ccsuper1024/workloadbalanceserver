#pragma once

#include <cstddef>
#include <memory>
#include <vector>

#include "http/HttpResponse.h"

namespace http
{
class HttpRequest;
}

namespace server
{

class BackendPool;

class LoadBalancer
{
public:
    explicit LoadBalancer(std::shared_ptr<BackendPool> pool);

    http::HttpResponse dispatch(const http::HttpRequest& request);

private:
    std::shared_ptr<BackendPool> pool_;
    std::size_t nextIndex_{0};
};

} // namespace server
