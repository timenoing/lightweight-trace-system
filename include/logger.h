#ifndef LOGGER_H
#define LOGGER_H
#include <iostream>
#include <fstream>
#include <mutex>
#include <string>
#include <ctime>
enum LogLevel {
    INFO,
    WARN,
    ERROR,
    FATAL
};
class Logger {
public:
    static Logger& Instance();
    void Log(LogLevel level, const std::string& msg);

private:
    Logger();
    ~Logger();
    std::mutex mtx_;
    std::ofstream log_file_;
    std::string GetTime();
    std::string LevelToString(LogLevel level);
};
#define LOG_INFO(msg)  Logger::Instance().Log(INFO, msg)
#define LOG_WARN(msg)  Logger::Instance().Log(WARN, msg)
#define LOG_ERROR(msg) Logger::Instance().Log(ERROR, msg)
#define LOG_FATAL(msg) Logger::Instance().Log(FATAL, msg)

#endif