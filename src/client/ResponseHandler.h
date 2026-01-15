#pragma once

#include <string>

namespace client
{

class ResponseHandler
{
public:
    static void printSummary(const std::string& rawResponse);
};

} // namespace client

