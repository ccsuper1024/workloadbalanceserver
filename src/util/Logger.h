#pragma once

#include <mutex>
#include <string>

namespace util
{

class Logger
{
public:
    static Logger& instance();

    void info(const std::string& message);
    void error(const std::string& message);

private:
    Logger() = default;

    void log(const std::string& level, const std::string& message);

    std::mutex mutex_;
};

} // namespace util

#define LOG_INFO(msg) util::Logger::instance().info(msg)
#define LOG_ERROR(msg) util::Logger::instance().error(msg)

