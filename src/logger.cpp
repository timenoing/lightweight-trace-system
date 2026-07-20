#include "logger.h"

Logger& Logger::Instance()
{
    static Logger ins;
    return ins;
}

Logger::Logger()
{
    log_file_.open("./logs/app.log", std::ios::app);
}

Logger::~Logger()
{
    if (log_file_.is_open())
    {
        log_file_.close();
    }
}

std::string Logger::GetTime()
{
    time_t now = time(nullptr);
    tm* t = localtime(&now);
    char buf[64] = {0};
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", t);
    return std::string(buf);
}

std::string Logger::LevelToString(LogLevel level)
{
    switch (level)
    {
        case INFO:  return "INFO";
        case WARN:  return "WARN";
        case ERROR: return "ERROR";
        case FATAL: return "FATAL";
        default:    return "UNKNOWN";
    }
}

void Logger::Log(LogLevel level, const std::string& msg)
{
    std::lock_guard<std::mutex> lock(mtx_);

    std::string time_str = GetTime();
    std::string level_str = LevelToString(level);
    std::string log_line = "[" + time_str + "][" + level_str + "] " + msg + "\n";

    std::cout << log_line;
    if (log_file_.is_open())
    {
        log_file_ << log_line;
    }
}