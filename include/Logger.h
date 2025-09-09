#pragma once

#include <string>
#include <fstream>
#include <memory>
#include <mutex>

namespace InDesignAutoStyler {

enum class LogLevel {
    DEBUG = 0,
    INFO = 1,
    WARNING = 2,
    ERROR = 3,
    CRITICAL = 4
};

/**
 * @brief Singleton logger class for the InDesign AutoStyler plugin
 * 
 * Provides thread-safe logging functionality with different log levels.
 * Logs can be written to both console and file.
 */
class Logger {
public:
    /**
     * @brief Get the singleton instance of the logger
     * @return Reference to the logger instance
     */
    static Logger& getInstance();

    /**
     * @brief Initialize the logger with a log file path
     * @param logFilePath Path to the log file
     * @param level Minimum log level to output
     */
    void initialize(const std::string& logFilePath, LogLevel level = LogLevel::INFO);

    /**
     * @brief Set the minimum log level
     * @param level Minimum level to output
     */
    void setLogLevel(LogLevel level);

    /**
     * @brief Log a debug message
     * @param message The message to log
     */
    void debug(const std::string& message);

    /**
     * @brief Log an info message
     * @param message The message to log
     */
    void info(const std::string& message);

    /**
     * @brief Log a warning message
     * @param message The message to log
     */
    void warning(const std::string& message);

    /**
     * @brief Log an error message
     * @param message The message to log
     */
    void error(const std::string& message);

    /**
     * @brief Log a critical message
     * @param message The message to log
     */
    void critical(const std::string& message);

    /**
     * @brief Log a message with specified level
     * @param level The log level
     * @param message The message to log
     */
    void log(LogLevel level, const std::string& message);

    // Disable copy constructor and assignment operator
    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;

private:
    Logger() = default;
    ~Logger() = default;

    std::string logLevelToString(LogLevel level) const;
    std::string getCurrentTimestamp() const;

    std::ofstream m_logFile;
    LogLevel m_currentLevel;
    std::mutex m_mutex;
    bool m_initialized;
};

// Convenience macros for easier logging
#define LOG_DEBUG(msg) Logger::getInstance().debug(msg)
#define LOG_INFO(msg) Logger::getInstance().info(msg)
#define LOG_WARNING(msg) Logger::getInstance().warning(msg)
#define LOG_ERROR(msg) Logger::getInstance().error(msg)
#define LOG_CRITICAL(msg) Logger::getInstance().critical(msg)

} // namespace InDesignAutoStyler
