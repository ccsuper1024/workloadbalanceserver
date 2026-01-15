#pragma once

#include <string>

namespace http
{
class HttpRequest;
class HttpResponse;
}

namespace server
{

class BackendWorker
{
public:
    explicit BackendWorker(int id);

    http::HttpResponse handleRequest(const http::HttpRequest& request);

    int id() const;

private:
    int id_{0};
};

} // namespace server

