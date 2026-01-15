#include "client/ResponseHandler.h"

#include <iostream>

namespace client
{

void ResponseHandler::printSummary(const std::string& rawResponse)
{
    std::cout << rawResponse << std::endl;
}

} // namespace client

