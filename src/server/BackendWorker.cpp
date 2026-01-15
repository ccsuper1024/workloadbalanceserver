#include "server/BackendWorker.h"

#include "http/HttpRequest.h"
#include "http/HttpResponse.h"

namespace server
{

BackendWorker::BackendWorker(int id)
    : id_(id)
{
}

http::HttpResponse BackendWorker::handleRequest(const http::HttpRequest& request)
{
    http::HttpResponse response;
    std::string body = "backend_id=" + std::to_string(id_) + " method=" + request.method() + " uri=" + request.uri();
    response.setBody(body);
    response.setHeader("Content-Type", "text/plain");
    return response;
}

int BackendWorker::id() const
{
    return id_;
}

} // namespace server

