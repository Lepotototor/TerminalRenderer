#include "logger.hh"

#include <fstream>

Logger::Logger(const std::string &filename)
    : os_{ filename }
{}
Logger::~Logger()
{
    os_.close();
}

std::string level_as_string(const LogLevel &level)
{
    switch (level)
    {
    case LogLevel::INFO:
        return "[INFO]";
    case LogLevel::DEBUG:
        return "[DEBUG]";
    case LogLevel::WARN:
        return "[WARN]";
    case LogLevel::ERROR:
        return "[ERROR]";

    default:
        return "[UNKNOW]";
    }
}

void Logger::log(const LogLevel level, const std::string &msg)
{
    os_ << level_as_string(level) << " " << msg << std::endl;
}
