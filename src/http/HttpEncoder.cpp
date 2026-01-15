#include "http/HttpEncoder.h"

#include <sstream>

#include "http/HttpResponse.h"

namespace http
{

std::string HttpEncoder::encodeResponse(const HttpResponse& response)
{
    std::ostringstream ss;
    ss << response.version() << " " << response.statusCode() << " " << response.reasonPhrase() << "\r\n";

    bool hasContentLength = response.hasHeader("Content-Length");

    for (const auto& pair : response.headers())
    {
        ss << pair.first << ": " << pair.second << "\r\n";
    }

    if (!hasContentLength)
    {
        ss << "Content-Length: " << response.body().size() << "\r\n";
    }

    ss << "\r\n";
    ss << response.body();
    return ss.str();
}

} // namespace http

