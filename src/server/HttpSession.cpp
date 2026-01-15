#include "server/HttpSession.h"

#include "http/HttpEncoder.h"
#include "http/HttpParser.h"
#include "http/HttpRequest.h"
#include "http/HttpResponse.h"
#include "net/TcpConnection.h"
#include "server/LoadBalancer.h"
#include "util/Logger.h"

namespace server
{

HttpSession::HttpSession(std::shared_ptr<net::TcpConnection> connection, std::shared_ptr<LoadBalancer> loadBalancer)
    : connection_(std::move(connection))
    , loadBalancer_(std::move(loadBalancer))
{
}

void HttpSession::handleReadable()
{
    if (!connection_->readToBuffer(buffer_))
    {
        return;
    }

    while (true)
    {
        http::HttpRequest request;
        http::HttpParser parser;
        std::size_t parsedBytes = 0;
        auto result = parser.parseRequest(buffer_, request, parsedBytes);

        if (result == http::HttpParser::ParseResult::Incomplete)
        {
            break;
        }

        if (result == http::HttpParser::ParseResult::Error)
        {
            util::Logger::instance().error("Parse error from fd=" + std::to_string(connection_->fd()));
            http::HttpResponse resp;
            resp.setStatusCode(400);
            resp.setReasonPhrase("Bad Request");
            resp.setBody("400 Bad Request");
            connection_->writeFromBuffer(http::HttpEncoder::encodeResponse(resp));
            buffer_.clear();
            break;
        }

        buffer_.erase(0, parsedBytes);

        // Validate Method
        if (request.method() != "GET" && request.method() != "POST")
        {
            http::HttpResponse resp;
            resp.setStatusCode(405);
            resp.setReasonPhrase("Method Not Allowed");
            resp.setBody("405 Method Not Allowed");
            connection_->writeFromBuffer(http::HttpEncoder::encodeResponse(resp));
            continue;
        }

        try
        {
            auto response = loadBalancer_->dispatch(request);
            auto raw = http::HttpEncoder::encodeResponse(response);
            connection_->writeFromBuffer(raw);
        }
        catch (const std::exception& e)
        {
            util::Logger::instance().error("Dispatch error: " + std::string(e.what()));
            http::HttpResponse resp;
            resp.setStatusCode(500);
            resp.setReasonPhrase("Internal Server Error");
            resp.setBody("500 Internal Server Error");
            connection_->writeFromBuffer(http::HttpEncoder::encodeResponse(resp));
        }
    }
}

} // namespace server
