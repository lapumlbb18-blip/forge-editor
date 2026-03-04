#ifndef FORGE_LOGGER_H
#define FORGE_LOGGER_H

#include <string>
#include <sstream>

namespace forge {

enum class LogLevel {
    Trace = 0,
    Debug = 1,
    Info = 2,
    Warn = 3,
    Error = 4,
    Fatal = 5
};

class Logger {
public:
    static void Init();
    static void Shutdown();
    
    static void Log(LogLevel level, const std::string& message);
    static void Trace(const std::string& message);
    static void Debug(const std::string& message);
    static void Info(const std::string& message);
    static void Warn(const std::string& message);
    static void Error(const std::string& message);
    static void Fatal(const std::string& message);
    
    static void SetLogLevel(LogLevel level);
    static LogLevel GetLogLevel();
    
private:
    static LogLevel s_LogLevel;
    static const char* LogLevelToString(LogLevel level);
};

// Macros for convenient logging with file/line info
#define FORGE_LOG_TRACE(msg) forge::Logger::Trace(msg)
#define FORGE_LOG_DEBUG(msg) forge::Logger::Debug(msg)
#define FORGE_LOG_INFO(msg) forge::Logger::Info(msg)
#define FORGE_LOG_WARN(msg) forge::Logger::Warn(msg)
#define FORGE_LOG_ERROR(msg) forge::Logger::Error(msg)
#define FORGE_LOG_FATAL(msg) forge::Logger::Fatal(msg)

} // namespace forge

#endif // FORGE_LOGGER_H
