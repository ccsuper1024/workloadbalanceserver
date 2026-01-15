#pragma once

#include <string>

namespace client
{

class RequestGenerator
{
public:
    static std::string makeGetRequest(const std::string& host, const std::string& path);
};

} // namespace client

