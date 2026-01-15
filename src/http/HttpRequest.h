#pragma once

#include <string>
#include <unordered_map>

namespace http
{

class HttpRequest
{
public:
    using HeaderMap = std::unordered_map<std::string, std::string>;

    void setMethod(const std::string& value);
    void setUri(const std::string& value);
    void setVersion(const std::string& value);
    void setHeader(const std::string& key, const std::string& value);
    void setBody(const std::string& value);

    const std::string& method() const;
    const std::string& uri() const;
    const std::string& version() const;
    const HeaderMap& headers() const;
    const std::string& body() const;

    bool hasHeader(const std::string& key) const;
    std::string header(const std::string& key) const;

private:
    std::string method_;
    std::string uri_;
    std::string version_{"HTTP/1.1"};
    HeaderMap headers_;
    std::string body_;
};

} // namespace http

