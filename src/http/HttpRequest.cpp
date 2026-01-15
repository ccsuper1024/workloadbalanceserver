#include "http/HttpRequest.h"

namespace http
{

void HttpRequest::setMethod(const std::string& value)
{
    method_ = value;
}

void HttpRequest::setUri(const std::string& value)
{
    uri_ = value;
}

void HttpRequest::setVersion(const std::string& value)
{
    version_ = value;
}

void HttpRequest::setHeader(const std::string& key, const std::string& value)
{
    headers_[key] = value;
}

void HttpRequest::setBody(const std::string& value)
{
    body_ = value;
}

const std::string& HttpRequest::method() const
{
    return method_;
}

const std::string& HttpRequest::uri() const
{
    return uri_;
}

const std::string& HttpRequest::version() const
{
    return version_;
}

const HttpRequest::HeaderMap& HttpRequest::headers() const
{
    return headers_;
}

const std::string& HttpRequest::body() const
{
    return body_;
}

bool HttpRequest::hasHeader(const std::string& key) const
{
    return headers_.find(key) != headers_.end();
}

std::string HttpRequest::header(const std::string& key) const
{
    auto it = headers_.find(key);
    if (it == headers_.end())
    {
        return {};
    }
    return it->second;
}

} // namespace http

