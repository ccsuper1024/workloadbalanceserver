#include "http/HttpResponse.h"

namespace http
{

void HttpResponse::setStatusCode(int code)
{
    statusCode_ = code;
}

void HttpResponse::setReasonPhrase(const std::string& value)
{
    reasonPhrase_ = value;
}

void HttpResponse::setVersion(const std::string& value)
{
    version_ = value;
}

void HttpResponse::setHeader(const std::string& key, const std::string& value)
{
    headers_[key] = value;
}

void HttpResponse::setBody(const std::string& value)
{
    body_ = value;
}

int HttpResponse::statusCode() const
{
    return statusCode_;
}

const std::string& HttpResponse::reasonPhrase() const
{
    return reasonPhrase_;
}

const std::string& HttpResponse::version() const
{
    return version_;
}

const HttpResponse::HeaderMap& HttpResponse::headers() const
{
    return headers_;
}

const std::string& HttpResponse::body() const
{
    return body_;
}

bool HttpResponse::hasHeader(const std::string& key) const
{
    return headers_.find(key) != headers_.end();
}

std::string HttpResponse::header(const std::string& key) const
{
    auto it = headers_.find(key);
    if (it == headers_.end())
    {
        return {};
    }
    return it->second;
}

} // namespace http

