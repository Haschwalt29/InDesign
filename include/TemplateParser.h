#pragma once

#include <string>
#include <map>
#include <vector>
#include <memory>
#include "rapidjson/document.h"
#include "rapidjson/writer.h"
#include "rapidjson/stringbuffer.h"

namespace InDesignAutoStyler {

/**
 * @brief Structure representing font information
 */
struct FontInfo {
    std::string family;
    std::string style; // "Regular", "Bold", "Italic", "BoldItalic"
    double size;
    bool isValid() const;
};

/**
 * @brief Structure representing color information
 */
struct ColorInfo {
    double red;
    double green;
    double blue;
    double alpha;
    bool isValid() const;
    std::string toHexString() const;
    static ColorInfo fromHexString(const std::string& hex);
};

/**
 * @brief Structure representing spacing information
 */
struct SpacingInfo {
    double before;
    double after;
    double left;
    double right;
    double leading; // Line spacing
    bool isValid() const;
};

/**
 * @brief Structure representing alignment
 */
enum class Alignment {
    LEFT,
    CENTER,
    RIGHT,
    JUSTIFY
};

/**
 * @brief Structure representing a style definition
 */
struct StyleDefinition {
    std::string name;
    FontInfo font;
    ColorInfo textColor;
    ColorInfo backgroundColor;
    SpacingInfo spacing;
    Alignment alignment;
    bool hasBorder;
    double borderWidth;
    ColorInfo borderColor;
    bool hasNumbering;
    std::string numberingFormat;
    int numberingStart;
    bool isValid() const;
};

/**
 * @brief Structure representing a complete style template
 */
struct StyleTemplate {
    std::string name;
    std::string description;
    std::string version;
    std::map<std::string, StyleDefinition> styles;
    std::string defaultParagraphStyle;
    std::string defaultHeadingStyle;
    bool isValid() const;
};

/**
 * @brief Template parser class for handling JSON style templates
 * 
 * Provides functionality to load, parse, validate, and save style templates
 * in JSON format using RapidJSON.
 */
class TemplateParser {
public:
    /**
     * @brief Constructor
     */
    TemplateParser();

    /**
     * @brief Destructor
     */
    ~TemplateParser();

    /**
     * @brief Load a style template from a JSON file
     * @param filePath Path to the JSON template file
     * @return The loaded style template
     * @throws AutoStylerException if loading fails
     */
    StyleTemplate loadTemplate(const std::string& filePath);

    /**
     * @brief Load a style template from JSON string
     * @param jsonString JSON string containing the template
     * @return The loaded style template
     * @throws AutoStylerException if parsing fails
     */
    StyleTemplate loadTemplateFromString(const std::string& jsonString);

    /**
     * @brief Save a style template to a JSON file
     * @param template The template to save
     * @param filePath Path where to save the template
     * @return True if successful, false otherwise
     */
    bool saveTemplate(const StyleTemplate& template, const std::string& filePath);

    /**
     * @brief Convert a style template to JSON string
     * @param template The template to convert
     * @return JSON string representation
     */
    std::string templateToJsonString(const StyleTemplate& template);

    /**
     * @brief Validate a style template
     * @param template The template to validate
     * @return True if valid, false otherwise
     */
    bool validateTemplate(const StyleTemplate& template);

    /**
     * @brief Get validation errors
     * @return Vector of validation error messages
     */
    const std::vector<std::string>& getValidationErrors() const;

    /**
     * @brief Clear validation errors
     */
    void clearValidationErrors();

    /**
     * @brief Create a default template
     * @return Default style template
     */
    static StyleTemplate createDefaultTemplate();

private:
    /**
     * @brief Parse a style definition from JSON
     * @param styleValue JSON value containing style definition
     * @return Parsed style definition
     */
    StyleDefinition parseStyleDefinition(const rapidjson::Value& styleValue);

    /**
     * @brief Parse font information from JSON
     * @param fontValue JSON value containing font info
     * @return Parsed font information
     */
    FontInfo parseFontInfo(const rapidjson::Value& fontValue);

    /**
     * @brief Parse color information from JSON
     * @param colorValue JSON value containing color info
     * @return Parsed color information
     */
    ColorInfo parseColorInfo(const rapidjson::Value& colorValue);

    /**
     * @brief Parse spacing information from JSON
     * @param spacingValue JSON value containing spacing info
     * @return Parsed spacing information
     */
    SpacingInfo parseSpacingInfo(const rapidjson::Value& spacingValue);

    /**
     * @brief Parse alignment from string
     * @param alignmentString String representation of alignment
     * @return Parsed alignment
     */
    Alignment parseAlignment(const std::string& alignmentString);

    /**
     * @brief Convert alignment to string
     * @param alignment The alignment to convert
     * @return String representation
     */
    std::string alignmentToString(Alignment alignment) const;

    /**
     * @brief Add validation error
     * @param error Error message
     */
    void addValidationError(const std::string& error);

    std::vector<std::string> m_validationErrors;
};

} // namespace InDesignAutoStyler
