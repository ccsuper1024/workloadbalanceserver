#include "http/HttpParser.h"

#include <sstream>
#include <algorithm> // for transform
#include <cctype>    // for tolower

#include "http/HttpRequest.h"

namespace http
{

namespace
{

std::string trim(const std::string& value)
{
    std::size_t begin = 0;
    while (begin < value.size() && (value[begin] == ' ' || value[begin] == '\t' || value[begin] == '\r' || value[begin] == '\n'))
    {
        ++begin;
    }
    std::size_t end = value.size();
    while (end > begin && (value[end - 1] == ' ' || value[end - 1] == '\t' || value[end - 1] == '\r' || value[end - 1] == '\n'))
    {
        --end;
    }
    return value.substr(begin, end - begin);
}

std::string toLower(const std::string& str)
{
    std::string lowerStr = str;
    std::transform(lowerStr.begin(), lowerStr.end(), lowerStr.begin(),
                   [](unsigned char c){ return std::tolower(c); });
    return lowerStr;
}

} // namespace

HttpParser::ParseResult HttpParser::parseRequest(const std::string& data, HttpRequest& request, std::size_t& parsedBytes)
{
    parsedBytes = 0;
    std::size_t headerEnd = data.find("\r\n\r\n");
    if (headerEnd == std::string::npos)
    {
        return ParseResult::Incomplete;
    }

    std::string headerPart = data.substr(0, headerEnd);
    std::istringstream headerStream(headerPart);
    std::string line;

    if (!std::getline(headerStream, line))
    {
        return ParseResult::Error;
    }
    if (!line.empty() && line.back() == '\r')
    {
        line.pop_back();
    }
    if (!parseRequestLine(line, request))
    {
        return ParseResult::Error;
    }

    std::size_t contentLength = 0;

    while (std::getline(headerStream, line))
    {
        if (!line.empty() && line.back() == '\r')
        {
            line.pop_back();
        }
        if (line.empty())
        {
            continue;
        }
        std::size_t pos = line.find(':');
        if (pos == std::string::npos)
        {
            return ParseResult::Error;
        }
        std::string key = trim(line.substr(0, pos));
        std::string value = trim(line.substr(pos + 1));
        request.setHeader(key, value);
        
        if (toLower(key) == "content-length")
        {
            try {
                contentLength = static_cast<std::size_t>(std::stoul(value));
            } catch (...) {
                return ParseResult::Error;
            }
        }
    }

    std::size_t bodyStart = headerEnd + 4;
    if (data.size() < bodyStart + contentLength)
    {
        return ParseResult::Incomplete;
    }

    std::string body = data.substr(bodyStart, contentLength);
    request.setBody(body);

    parsedBytes = bodyStart + contentLength;
    return ParseResult::Success;
}

bool HttpParser::parseRequestLine(const std::string& line, HttpRequest& request)
{
    std::istringstream ss(line);
    std::string method;
    std::string uri;
    std::string version;
    if (!(ss >> method >> uri >> version))
    {
        return false;
    }
    request.setMethod(method);
    request.setUri(uri);
    request.setVersion(version);
    return true;
}

} // namespace http
