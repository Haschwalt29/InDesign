#pragma once

#include <string>
#include <exception>
#include <vector>
#include <functional>

namespace InDesignAutoStyler {

/**
 * @brief Custom exception class for InDesign AutoStyler errors
 */
class AutoStylerException : public std::exception {
public:
    explicit AutoStylerException(const std::string& message);
    explicit AutoStylerException(const std::string& message, int errorCode);
    
    const char* what() const noexcept override;
    int getErrorCode() const noexcept;
    const std::string& getMessage() const noexcept;

private:
    std::string m_message;
    int m_errorCode;
};

/**
 * @brief Error codes used throughout the plugin
 */
enum class ErrorCode {
    SUCCESS = 0,
    FILE_NOT_FOUND = 1001,
    FILE_READ_ERROR = 1002,
    FILE_WRITE_ERROR = 1003,
    INVALID_FILE_FORMAT = 1004,
    JSON_PARSE_ERROR = 2001,
    JSON_VALIDATION_ERROR = 2002,
    TEMPLATE_LOAD_ERROR = 2003,
    STYLE_APPLICATION_ERROR = 3001,
    INVALID_STYLE_DEFINITION = 3002,
    DOCUMENT_IMPORT_ERROR = 4001,
    DOCUMENT_EXPORT_ERROR = 4002,
    INVALID_DOCUMENT_STATE = 4003,
    UI_INITIALIZATION_ERROR = 5001,
    UI_UPDATE_ERROR = 5002,
    SDK_ERROR = 6001,
    UNKNOWN_ERROR = 9999
};

/**
 * @brief Error handler class for managing and reporting errors
 * 
 * Provides centralized error handling with logging and user notification.
 */
class ErrorHandler {
public:
    /**
     * @brief Get the singleton instance of the error handler
     * @return Reference to the error handler instance
     */
    static ErrorHandler& getInstance();

    /**
     * @brief Handle an error with logging and optional user notification
     * @param errorCode The error code
     * @param message Error message
     * @param showToUser Whether to show error to user
     */
    void handleError(ErrorCode errorCode, const std::string& message, bool showToUser = true);

    /**
     * @brief Handle an exception with logging and optional user notification
     * @param exception The exception to handle
     * @param showToUser Whether to show error to user
     */
    void handleException(const std::exception& exception, bool showToUser = true);

    /**
     * @brief Set a callback function for user notifications
     * @param callback Function to call when showing errors to user
     */
    void setUserNotificationCallback(std::function<void(const std::string&)> callback);

    /**
     * @brief Get the last error that occurred
     * @return The last error code
     */
    ErrorCode getLastError() const;

    /**
     * @brief Get the last error message
     * @return The last error message
     */
    const std::string& getLastErrorMessage() const;

    /**
     * @brief Clear the last error
     */
    void clearLastError();

    /**
     * @brief Check if there was an error
     * @return True if there was an error
     */
    bool hasError() const;

    /**
     * @brief Get error code as string
     * @param errorCode The error code
     * @return String representation of the error code
     */
    static std::string errorCodeToString(ErrorCode errorCode);

    // Disable copy constructor and assignment operator
    ErrorHandler(const ErrorHandler&) = delete;
    ErrorHandler& operator=(const ErrorHandler&) = delete;

private:
    ErrorHandler() = default;
    ~ErrorHandler() = default;

    void logError(ErrorCode errorCode, const std::string& message);
    void notifyUser(const std::string& message);

    ErrorCode m_lastError;
    std::string m_lastErrorMessage;
    std::function<void(const std::string&)> m_userNotificationCallback;
};

// Convenience macros for error handling
#define HANDLE_ERROR(code, msg) ErrorHandler::getInstance().handleError(code, msg)
#define HANDLE_EXCEPTION(ex) ErrorHandler::getInstance().handleException(ex)
#define THROW_ERROR(code, msg) throw AutoStylerException(msg, static_cast<int>(code))

} // namespace InDesignAutoStyler
