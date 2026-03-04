#include "Logger.h"
#include <iostream>
#include <chrono>
#include <iomanip>

namespace forge {

LogLevel Logger::s_LogLevel = LogLevel::Info;

void Logger::Init() {
    s_LogLevel = LogLevel::Info;
}

void Logger::Shutdown() {
    // Cleanup if needed
}

void Logger::Log(LogLevel level, const std::string& message) {
    if (level < s_LogLevel) {
        return;
    }
    
    // Get current time
    auto now = std::chrono::system_clock::now();
    auto time = std::chrono::system_clock::to_time_t(now);
    
    std::stringstream ss;
    ss << std::put_time(std::localtime(&time), "%H:%M:%S");
    
    // Color coding for different log levels
    const char* color = "\033[0m";
    #ifdef _WIN32
        // Windows console colors (simplified)
    #else
        switch (level) {
            case LogLevel::Trace:   color = "\033[90m"; break;  // Gray
            case LogLevel::Debug:   color = "\033[36m"; break;  // Cyan
            case LogLevel::Info:    color = "\033[32m"; break;  // Green
            case LogLevel::Warn:    color = "\033[33m"; break;  // Yellow
            case LogLevel::Error:   color = "\033[31m"; break;  // Red
            case LogLevel::Fatal:   color = "\033[35m"; break;  // Magenta
        }
    #endif
    
    std::cout << color << "[" << ss.str() << "] [" 
              << LogLevelToString(level) << "] " << message << "\033[0m" << std::endl;
    
    // Fatal logs also go to stderr
    if (level == LogLevel::Fatal) {
        std::cerr << color << "[FATAL] " << message << "\033[0m" << std::endl;
    }
}

void Logger::Trace(const std::string& message) {
    Log(LogLevel::Trace, message);
}

void Logger::Debug(const std::string& message) {
    Log(LogLevel::Debug, message);
}

void Logger::Info(const std::string& message) {
    Log(LogLevel::Info, message);
}

void Logger::Warn(const std::string& message) {
    Log(LogLevel::Warn, message);
}

void Logger::Error(const std::string& message) {
    Log(LogLevel::Error, message);
}

void Logger::Fatal(const std::string& message) {
    Log(LogLevel::Fatal, message);
}

void Logger::SetLogLevel(LogLevel level) {
    s_LogLevel = level;
}

LogLevel Logger::GetLogLevel() {
    return s_LogLevel;
}

const char* Logger::LogLevelToString(LogLevel level) {
    switch (level) {
        case LogLevel::Trace:   return "TRACE";
        case LogLevel::Debug:   return "DEBUG";
        case LogLevel::Info:    return "INFO";
        case LogLevel::Warn:    return "WARN";
        case LogLevel::Error:   return "ERROR";
        case LogLevel::Fatal:   return "FATAL";
        default:                return "UNKNOWN";
    }
}

} // namespace forge
