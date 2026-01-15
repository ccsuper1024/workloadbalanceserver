#include <cassert>
#include <string>

#include "http/HttpParser.h"
#include "http/HttpRequest.h"

int main()
{
    std::string raw = "GET /test HTTP/1.1\r\nHost: example.com\r\nContent-Length: 5\r\n\r\nhello";

    http::HttpRequest request;
    http::HttpParser parser;
    std::size_t parsedBytes = 0;
    auto result = parser.parseRequest(raw, request, parsedBytes);

    assert(result == http::HttpParser::ParseResult::Success);
    assert(request.method() == "GET");
    assert(request.uri() == "/test");
    assert(request.version() == "HTTP/1.1");
    assert(request.header("Host") == "example.com");
    assert(request.body() == "hello");

    return 0;
}

