#pragma once

#include <cstddef>
#include <string>

namespace http
{

class HttpRequest;

class HttpParser
{
public:
    enum class ParseResult
    {
        Incomplete,
        Success,
        Error
    };

    ParseResult parseRequest(const std::string& data, HttpRequest& request, std::size_t& parsedBytes);

private:
    static bool parseRequestLine(const std::string& line, HttpRequest& request);
};

} // namespace http

