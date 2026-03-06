#pragma once

#include <fstream>
#include <iostream>

enum LogLevel
{
    INFO = 0,
    DEBUG,
    WARN,
    ERROR,
};

class Logger
{
private:
    LogLevel level_;
    std::ofstream os_;

public:
    Logger(const std::string &filename);
    ~Logger();

    inline LogLevel level() const
    {
        return level_;
    }
    inline void set_level(LogLevel lvl)
    {
        level_ = lvl;
    }

    void log(const LogLevel level, const std::string &msg);

    template <typename T>
    void log(const T &msg)
    {
        os_ << msg << std::endl;
    }

    void log(const std::string &msg)
    {
        log(level_, msg);
    }

    void info(const std::string &msg)
    {
        log(LogLevel::WARN, msg);
    }
    void debug(const std::string &msg)
    {
        log(LogLevel::DEBUG, msg);
    }
    void warn(const std::string &msg)
    {
        log(LogLevel::WARN, msg);
    }
    void error(const std::string &msg)
    {
        log(LogLevel::ERROR, msg);
    }
};

static Logger logger{ "out.log" };

template <typename T>
inline void log(const T &msg)
{
    logger.log(msg);
}

inline LogLevel level()
{
    return logger.level();
}
inline void set_level(LogLevel lvl)
{
    logger.set_level(lvl);
}

inline void log(const LogLevel level, const std::string &msg)
{
    logger.log(level, msg);
}
inline void log(const std::string &msg)
{
    logger.log(msg);
}

inline void info(const std::string &msg)
{
    logger.info(msg);
}
inline void debug(const std::string &msg)
{
    logger.debug(msg);
}
inline void warn(const std::string &msg)
{
    logger.warn(msg);
}
inline void error(const std::string &msg)
{
    logger.error(msg);
}
