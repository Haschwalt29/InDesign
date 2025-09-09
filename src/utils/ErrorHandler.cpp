#include "ErrorHandler.h"
#include "Logger.h"
#include <sstream>

namespace InDesignAutoStyler {

AutoStylerException::AutoStylerException(const std::string& message)
    : m_message(message), m_errorCode(static_cast<int>(ErrorCode::UNKNOWN_ERROR)) {
}

AutoStylerException::AutoStylerException(const std::string& message, int errorCode)
    : m_message(message), m_errorCode(errorCode) {
}

const char* AutoStylerException::what() const noexcept {
    return m_message.c_str();
}

int AutoStylerException::getErrorCode() const noexcept {
    return m_errorCode;
}

const std::string& AutoStylerException::getMessage() const noexcept {
    return m_message;
}

ErrorHandler& ErrorHandler::getInstance() {
    static ErrorHandler instance;
    return instance;
}

void ErrorHandler::handleError(ErrorCode errorCode, const std::string& message, bool showToUser) {
    m_lastError = errorCode;
    m_lastErrorMessage = message;
    
    // Log the error
    logError(errorCode, message);
    
    // Show to user if requested
    if (showToUser) {
        notifyUser(message);
    }
}

void ErrorHandler::handleException(const std::exception& exception, bool showToUser) {
    std::string message = "Exception: " + std::string(exception.what());
    
    // Try to cast to our custom exception to get error code
    const AutoStylerException* autoStylerEx = dynamic_cast<const AutoStylerException*>(&exception);
    if (autoStylerEx) {
        m_lastError = static_cast<ErrorCode>(autoStylerEx->getErrorCode());
        m_lastErrorMessage = autoStylerEx->getMessage();
    } else {
        m_lastError = ErrorCode::UNKNOWN_ERROR;
        m_lastErrorMessage = message;
    }
    
    // Log the exception
    LOG_ERROR(message);
    
    // Show to user if requested
    if (showToUser) {
        notifyUser(message);
    }
}

void ErrorHandler::setUserNotificationCallback(std::function<void(const std::string&)> callback) {
    m_userNotificationCallback = callback;
}

ErrorCode ErrorHandler::getLastError() const {
    return m_lastError;
}

const std::string& ErrorHandler::getLastErrorMessage() const {
    return m_lastErrorMessage;
}

void ErrorHandler::clearLastError() {
    m_lastError = ErrorCode::SUCCESS;
    m_lastErrorMessage.clear();
}

bool ErrorHandler::hasError() const {
    return m_lastError != ErrorCode::SUCCESS;
}

std::string ErrorHandler::errorCodeToString(ErrorCode errorCode) {
    switch (errorCode) {
        case ErrorCode::SUCCESS:
            return "SUCCESS";
        case ErrorCode::FILE_NOT_FOUND:
            return "FILE_NOT_FOUND";
        case ErrorCode::FILE_READ_ERROR:
            return "FILE_READ_ERROR";
        case ErrorCode::FILE_WRITE_ERROR:
            return "FILE_WRITE_ERROR";
        case ErrorCode::INVALID_FILE_FORMAT:
            return "INVALID_FILE_FORMAT";
        case ErrorCode::JSON_PARSE_ERROR:
            return "JSON_PARSE_ERROR";
        case ErrorCode::JSON_VALIDATION_ERROR:
            return "JSON_VALIDATION_ERROR";
        case ErrorCode::TEMPLATE_LOAD_ERROR:
            return "TEMPLATE_LOAD_ERROR";
        case ErrorCode::STYLE_APPLICATION_ERROR:
            return "STYLE_APPLICATION_ERROR";
        case ErrorCode::INVALID_STYLE_DEFINITION:
            return "INVALID_STYLE_DEFINITION";
        case ErrorCode::DOCUMENT_IMPORT_ERROR:
            return "DOCUMENT_IMPORT_ERROR";
        case ErrorCode::DOCUMENT_EXPORT_ERROR:
            return "DOCUMENT_EXPORT_ERROR";
        case ErrorCode::INVALID_DOCUMENT_STATE:
            return "INVALID_DOCUMENT_STATE";
        case ErrorCode::UI_INITIALIZATION_ERROR:
            return "UI_INITIALIZATION_ERROR";
        case ErrorCode::UI_UPDATE_ERROR:
            return "UI_UPDATE_ERROR";
        case ErrorCode::SDK_ERROR:
            return "SDK_ERROR";
        case ErrorCode::UNKNOWN_ERROR:
            return "UNKNOWN_ERROR";
        default:
            return "UNKNOWN_ERROR_CODE";
    }
}

void ErrorHandler::logError(ErrorCode errorCode, const std::string& message) {
    std::string errorCodeStr = errorCodeToString(errorCode);
    std::string logMessage = "Error [" + errorCodeStr + "]: " + message;
    
    switch (errorCode) {
        case ErrorCode::SUCCESS:
            LOG_INFO(logMessage);
            break;
        case ErrorCode::FILE_NOT_FOUND:
        case ErrorCode::FILE_READ_ERROR:
        case ErrorCode::FILE_WRITE_ERROR:
        case ErrorCode::INVALID_FILE_FORMAT:
            LOG_ERROR(logMessage);
            break;
        case ErrorCode::JSON_PARSE_ERROR:
        case ErrorCode::JSON_VALIDATION_ERROR:
        case ErrorCode::TEMPLATE_LOAD_ERROR:
            LOG_ERROR(logMessage);
            break;
        case ErrorCode::STYLE_APPLICATION_ERROR:
        case ErrorCode::INVALID_STYLE_DEFINITION:
            LOG_ERROR(logMessage);
            break;
        case ErrorCode::DOCUMENT_IMPORT_ERROR:
        case ErrorCode::DOCUMENT_EXPORT_ERROR:
        case ErrorCode::INVALID_DOCUMENT_STATE:
            LOG_ERROR(logMessage);
            break;
        case ErrorCode::UI_INITIALIZATION_ERROR:
        case ErrorCode::UI_UPDATE_ERROR:
            LOG_ERROR(logMessage);
            break;
        case ErrorCode::SDK_ERROR:
            LOG_CRITICAL(logMessage);
            break;
        case ErrorCode::UNKNOWN_ERROR:
        default:
            LOG_CRITICAL(logMessage);
            break;
    }
}

void ErrorHandler::notifyUser(const std::string& message) {
    if (m_userNotificationCallback) {
        m_userNotificationCallback(message);
    } else {
        // Fallback to console output
        std::cerr << "User Notification: " << message << std::endl;
    }
}

} // namespace InDesignAutoStyler
