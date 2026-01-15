#include "util/Logger.h"

#include <chrono>
#include <ctime>
#include <iostream>

namespace util
{

Logger& Logger::instance()
{
    static Logger instance;
    return instance;
}

void Logger::info(const std::string& message)
{
    log("INFO", message);
}

void Logger::error(const std::string& message)
{
    log("ERROR", message);
}

void Logger::log(const std::string& level, const std::string& message)
{
    std::lock_guard<std::mutex> lock(mutex_);
    auto now = std::chrono::system_clock::now();
    std::time_t t = std::chrono::system_clock::to_time_t(now);
    std::tm tm;
    localtime_r(&t, &tm);
    char buf[64];
    std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &tm);
    std::cout << "[" << buf << "] " << level << " " << message << std::endl;
}

} // namespace util

