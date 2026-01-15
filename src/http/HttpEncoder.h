#pragma once

#include <string>

namespace http
{

class HttpResponse;

class HttpEncoder
{
public:
    static std::string encodeResponse(const HttpResponse& response);
};

} // namespace http

