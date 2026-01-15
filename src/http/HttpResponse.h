#pragma once

#include <string>
#include <unordered_map>

namespace http
{

class HttpResponse
{
public:
    using HeaderMap = std::unordered_map<std::string, std::string>;

    void setStatusCode(int code);
    void setReasonPhrase(const std::string& value);
    void setVersion(const std::string& value);
    void setHeader(const std::string& key, const std::string& value);
    void setBody(const std::string& value);

    int statusCode() const;
    const std::string& reasonPhrase() const;
    const std::string& version() const;
    const HeaderMap& headers() const;
    const std::string& body() const;

    bool hasHeader(const std::string& key) const;
    std::string header(const std::string& key) const;

private:
    int statusCode_{200};
    std::string reasonPhrase_{"OK"};
    std::string version_{"HTTP/1.1"};
    HeaderMap headers_;
    std::string body_;
};

} // namespace http

