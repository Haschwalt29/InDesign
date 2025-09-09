#include "TemplateParser.h"
#include "ErrorHandler.h"
#include "Logger.h"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <cctype>

namespace InDesignAutoStyler {

TemplateParser::TemplateParser() {
    m_validationErrors.clear();
}

TemplateParser::~TemplateParser() {
    clearValidationErrors();
}

StyleTemplate TemplateParser::loadTemplate(const std::string& filePath) {
    LOG_INFO("Loading template from file: " + filePath);
    
    std::ifstream file(filePath);
    if (!file.is_open()) {
        THROW_ERROR(ErrorCode::FILE_NOT_FOUND, "Could not open template file: " + filePath);
    }
    
    std::stringstream buffer;
    buffer << file.rdbuf();
    file.close();
    
    return loadTemplateFromString(buffer.str());
}

StyleTemplate TemplateParser::loadTemplateFromString(const std::string& jsonString) {
    LOG_DEBUG("Parsing template from JSON string");
    
    rapidjson::Document document;
    document.Parse(jsonString.c_str());
    
    if (document.HasParseError()) {
        std::string errorMsg = "JSON parse error at offset " + 
                              std::to_string(document.GetParseErrorOffset()) + 
                              ": " + rapidjson::GetParseError_En(document.GetParseError());
        THROW_ERROR(ErrorCode::JSON_PARSE_ERROR, errorMsg);
    }
    
    if (!document.IsObject()) {
        THROW_ERROR(ErrorCode::JSON_VALIDATION_ERROR, "Template must be a JSON object");
    }
    
    StyleTemplate template_;
    clearValidationErrors();
    
    // Parse template name
    if (document.HasMember("name") && document["name"].IsString()) {
        template_.name = document["name"].GetString();
    } else {
        addValidationError("Template must have a 'name' field");
    }
    
    // Parse description
    if (document.HasMember("description") && document["description"].IsString()) {
        template_.description = document["description"].GetString();
    }
    
    // Parse version
    if (document.HasMember("version") && document["version"].IsString()) {
        template_.version = document["version"].GetString();
    } else {
        template_.version = "1.0.0";
    }
    
    // Parse default styles
    if (document.HasMember("defaultParagraphStyle") && document["defaultParagraphStyle"].IsString()) {
        template_.defaultParagraphStyle = document["defaultParagraphStyle"].GetString();
    }
    
    if (document.HasMember("defaultHeadingStyle") && document["defaultHeadingStyle"].IsString()) {
        template_.defaultHeadingStyle = document["defaultHeadingStyle"].GetString();
    }
    
    // Parse styles
    if (document.HasMember("styles") && document["styles"].IsObject()) {
        const rapidjson::Value& styles = document["styles"];
        for (auto it = styles.MemberBegin(); it != styles.MemberEnd(); ++it) {
            if (it->value.IsObject()) {
                std::string styleName = it->name.GetString();
                StyleDefinition styleDef = parseStyleDefinition(it->value);
                styleDef.name = styleName;
                template_.styles[styleName] = styleDef;
            } else {
                addValidationError("Style '" + std::string(it->name.GetString()) + "' must be an object");
            }
        }
    } else {
        addValidationError("Template must have a 'styles' object");
    }
    
    if (!validateTemplate(template_)) {
        std::string errorMsg = "Template validation failed: ";
        for (const auto& error : m_validationErrors) {
            errorMsg += error + "; ";
        }
        THROW_ERROR(ErrorCode::JSON_VALIDATION_ERROR, errorMsg);
    }
    
    LOG_INFO("Successfully loaded template: " + template_.name);
    return template_;
}

bool TemplateParser::saveTemplate(const StyleTemplate& template_, const std::string& filePath) {
    LOG_INFO("Saving template to file: " + filePath);
    
    std::string jsonString = templateToJsonString(template_);
    
    std::ofstream file(filePath);
    if (!file.is_open()) {
        HANDLE_ERROR(ErrorCode::FILE_WRITE_ERROR, "Could not create template file: " + filePath);
        return false;
    }
    
    file << jsonString;
    file.close();
    
    LOG_INFO("Successfully saved template: " + template_.name);
    return true;
}

std::string TemplateParser::templateToJsonString(const StyleTemplate& template_) {
    rapidjson::Document document;
    document.SetObject();
    rapidjson::Document::AllocatorType& allocator = document.GetAllocator();
    
    // Add basic template information
    document.AddMember("name", rapidjson::StringRef(template_.name.c_str()), allocator);
    document.AddMember("description", rapidjson::StringRef(template_.description.c_str()), allocator);
    document.AddMember("version", rapidjson::StringRef(template_.version.c_str()), allocator);
    document.AddMember("defaultParagraphStyle", rapidjson::StringRef(template_.defaultParagraphStyle.c_str()), allocator);
    document.AddMember("defaultHeadingStyle", rapidjson::StringRef(template_.defaultHeadingStyle.c_str()), allocator);
    
    // Add styles
    rapidjson::Value styles(rapidjson::kObjectType);
    for (const auto& stylePair : template_.styles) {
        const StyleDefinition& styleDef = stylePair.second;
        rapidjson::Value styleValue(rapidjson::kObjectType);
        
        // Font information
        rapidjson::Value font(rapidjson::kObjectType);
        font.AddMember("family", rapidjson::StringRef(styleDef.font.family.c_str()), allocator);
        font.AddMember("style", rapidjson::StringRef(styleDef.font.style.c_str()), allocator);
        font.AddMember("size", styleDef.font.size, allocator);
        styleValue.AddMember("font", font, allocator);
        
        // Text color
        rapidjson::Value textColor(rapidjson::kObjectType);
        textColor.AddMember("red", styleDef.textColor.red, allocator);
        textColor.AddMember("green", styleDef.textColor.green, allocator);
        textColor.AddMember("blue", styleDef.textColor.blue, allocator);
        textColor.AddMember("alpha", styleDef.textColor.alpha, allocator);
        styleValue.AddMember("textColor", textColor, allocator);
        
        // Background color
        rapidjson::Value backgroundColor(rapidjson::kObjectType);
        backgroundColor.AddMember("red", styleDef.backgroundColor.red, allocator);
        backgroundColor.AddMember("green", styleDef.backgroundColor.green, allocator);
        backgroundColor.AddMember("blue", styleDef.backgroundColor.blue, allocator);
        backgroundColor.AddMember("alpha", styleDef.backgroundColor.alpha, allocator);
        styleValue.AddMember("backgroundColor", backgroundColor, allocator);
        
        // Spacing
        rapidjson::Value spacing(rapidjson::kObjectType);
        spacing.AddMember("before", styleDef.spacing.before, allocator);
        spacing.AddMember("after", styleDef.spacing.after, allocator);
        spacing.AddMember("left", styleDef.spacing.left, allocator);
        spacing.AddMember("right", styleDef.spacing.right, allocator);
        spacing.AddMember("leading", styleDef.spacing.leading, allocator);
        styleValue.AddMember("spacing", spacing, allocator);
        
        // Alignment
        styleValue.AddMember("alignment", rapidjson::StringRef(alignmentToString(styleDef.alignment).c_str()), allocator);
        
        // Border
        styleValue.AddMember("hasBorder", styleDef.hasBorder, allocator);
        styleValue.AddMember("borderWidth", styleDef.borderWidth, allocator);
        
        rapidjson::Value borderColor(rapidjson::kObjectType);
        borderColor.AddMember("red", styleDef.borderColor.red, allocator);
        borderColor.AddMember("green", styleDef.borderColor.green, allocator);
        borderColor.AddMember("blue", styleDef.borderColor.blue, allocator);
        borderColor.AddMember("alpha", styleDef.borderColor.alpha, allocator);
        styleValue.AddMember("borderColor", borderColor, allocator);
        
        // Numbering
        styleValue.AddMember("hasNumbering", styleDef.hasNumbering, allocator);
        styleValue.AddMember("numberingFormat", rapidjson::StringRef(styleDef.numberingFormat.c_str()), allocator);
        styleValue.AddMember("numberingStart", styleDef.numberingStart, allocator);
        
        styles.AddMember(rapidjson::StringRef(stylePair.first.c_str()), styleValue, allocator);
    }
    document.AddMember("styles", styles, allocator);
    
    // Convert to string
    rapidjson::StringBuffer buffer;
    rapidjson::Writer<rapidjson::StringBuffer> writer(buffer);
    document.Accept(writer);
    
    return buffer.GetString();
}

bool TemplateParser::validateTemplate(const StyleTemplate& template_) {
    clearValidationErrors();
    
    if (template_.name.empty()) {
        addValidationError("Template name cannot be empty");
    }
    
    if (template_.styles.empty()) {
        addValidationError("Template must have at least one style");
    }
    
    for (const auto& stylePair : template_.styles) {
        const StyleDefinition& styleDef = stylePair.second;
        
        if (styleDef.name.empty()) {
            addValidationError("Style name cannot be empty");
        }
        
        if (!styleDef.font.isValid()) {
            addValidationError("Style '" + styleDef.name + "' has invalid font information");
        }
        
        if (!styleDef.textColor.isValid()) {
            addValidationError("Style '" + styleDef.name + "' has invalid text color");
        }
        
        if (!styleDef.spacing.isValid()) {
            addValidationError("Style '" + styleDef.name + "' has invalid spacing");
        }
    }
    
    return m_validationErrors.empty();
}

const std::vector<std::string>& TemplateParser::getValidationErrors() const {
    return m_validationErrors;
}

void TemplateParser::clearValidationErrors() {
    m_validationErrors.clear();
}

StyleTemplate TemplateParser::createDefaultTemplate() {
    StyleTemplate template_;
    template_.name = "Default Template";
    template_.description = "A default template with basic paragraph and heading styles";
    template_.version = "1.0.0";
    template_.defaultParagraphStyle = "paragraph";
    template_.defaultHeadingStyle = "heading1";
    
    // Create heading1 style
    StyleDefinition heading1;
    heading1.name = "heading1";
    heading1.font = {"Arial", "Bold", 24.0};
    heading1.textColor = {0.0, 0.0, 0.0, 1.0}; // Black
    heading1.backgroundColor = {1.0, 1.0, 1.0, 0.0}; // Transparent
    heading1.spacing = {18.0, 12.0, 0.0, 0.0, 1.2};
    heading1.alignment = Alignment::LEFT;
    heading1.hasBorder = false;
    heading1.borderWidth = 0.0;
    heading1.borderColor = {0.0, 0.0, 0.0, 1.0};
    heading1.hasNumbering = false;
    heading1.numberingFormat = "";
    heading1.numberingStart = 1;
    template_.styles["heading1"] = heading1;
    
    // Create paragraph style
    StyleDefinition paragraph;
    paragraph.name = "paragraph";
    paragraph.font = {"Arial", "Regular", 12.0};
    paragraph.textColor = {0.0, 0.0, 0.0, 1.0}; // Black
    paragraph.backgroundColor = {1.0, 1.0, 1.0, 0.0}; // Transparent
    paragraph.spacing = {0.0, 6.0, 0.0, 0.0, 1.15};
    paragraph.alignment = Alignment::JUSTIFY;
    paragraph.hasBorder = false;
    paragraph.borderWidth = 0.0;
    paragraph.borderColor = {0.0, 0.0, 0.0, 1.0};
    paragraph.hasNumbering = false;
    paragraph.numberingFormat = "";
    paragraph.numberingStart = 1;
    template_.styles["paragraph"] = paragraph;
    
    return template_;
}

StyleDefinition TemplateParser::parseStyleDefinition(const rapidjson::Value& styleValue) {
    StyleDefinition styleDef;
    
    // Parse font
    if (styleValue.HasMember("font") && styleValue["font"].IsObject()) {
        styleDef.font = parseFontInfo(styleValue["font"]);
    }
    
    // Parse text color
    if (styleValue.HasMember("textColor") && styleValue["textColor"].IsObject()) {
        styleDef.textColor = parseColorInfo(styleValue["textColor"]);
    }
    
    // Parse background color
    if (styleValue.HasMember("backgroundColor") && styleValue["backgroundColor"].IsObject()) {
        styleDef.backgroundColor = parseColorInfo(styleValue["backgroundColor"]);
    }
    
    // Parse spacing
    if (styleValue.HasMember("spacing") && styleValue["spacing"].IsObject()) {
        styleDef.spacing = parseSpacingInfo(styleValue["spacing"]);
    }
    
    // Parse alignment
    if (styleValue.HasMember("alignment") && styleValue["alignment"].IsString()) {
        styleDef.alignment = parseAlignment(styleValue["alignment"].GetString());
    }
    
    // Parse border
    if (styleValue.HasMember("hasBorder") && styleValue["hasBorder"].IsBool()) {
        styleDef.hasBorder = styleValue["hasBorder"].GetBool();
    }
    
    if (styleValue.HasMember("borderWidth") && styleValue["borderWidth"].IsNumber()) {
        styleDef.borderWidth = styleValue["borderWidth"].GetDouble();
    }
    
    if (styleValue.HasMember("borderColor") && styleValue["borderColor"].IsObject()) {
        styleDef.borderColor = parseColorInfo(styleValue["borderColor"]);
    }
    
    // Parse numbering
    if (styleValue.HasMember("hasNumbering") && styleValue["hasNumbering"].IsBool()) {
        styleDef.hasNumbering = styleValue["hasNumbering"].GetBool();
    }
    
    if (styleValue.HasMember("numberingFormat") && styleValue["numberingFormat"].IsString()) {
        styleDef.numberingFormat = styleValue["numberingFormat"].GetString();
    }
    
    if (styleValue.HasMember("numberingStart") && styleValue["numberingStart"].IsInt()) {
        styleDef.numberingStart = styleValue["numberingStart"].GetInt();
    }
    
    return styleDef;
}

FontInfo TemplateParser::parseFontInfo(const rapidjson::Value& fontValue) {
    FontInfo font;
    
    if (fontValue.HasMember("family") && fontValue["family"].IsString()) {
        font.family = fontValue["family"].GetString();
    }
    
    if (fontValue.HasMember("style") && fontValue["style"].IsString()) {
        font.style = fontValue["style"].GetString();
    }
    
    if (fontValue.HasMember("size") && fontValue["size"].IsNumber()) {
        font.size = fontValue["size"].GetDouble();
    }
    
    return font;
}

ColorInfo TemplateParser::parseColorInfo(const rapidjson::Value& colorValue) {
    ColorInfo color;
    
    if (colorValue.HasMember("red") && colorValue["red"].IsNumber()) {
        color.red = colorValue["red"].GetDouble();
    }
    
    if (colorValue.HasMember("green") && colorValue["green"].IsNumber()) {
        color.green = colorValue["green"].GetDouble();
    }
    
    if (colorValue.HasMember("blue") && colorValue["blue"].IsNumber()) {
        color.blue = colorValue["blue"].GetDouble();
    }
    
    if (colorValue.HasMember("alpha") && colorValue["alpha"].IsNumber()) {
        color.alpha = colorValue["alpha"].GetDouble();
    }
    
    return color;
}

SpacingInfo TemplateParser::parseSpacingInfo(const rapidjson::Value& spacingValue) {
    SpacingInfo spacing;
    
    if (spacingValue.HasMember("before") && spacingValue["before"].IsNumber()) {
        spacing.before = spacingValue["before"].GetDouble();
    }
    
    if (spacingValue.HasMember("after") && spacingValue["after"].IsNumber()) {
        spacing.after = spacingValue["after"].GetDouble();
    }
    
    if (spacingValue.HasMember("left") && spacingValue["left"].IsNumber()) {
        spacing.left = spacingValue["left"].GetDouble();
    }
    
    if (spacingValue.HasMember("right") && spacingValue["right"].IsNumber()) {
        spacing.right = spacingValue["right"].GetDouble();
    }
    
    if (spacingValue.HasMember("leading") && spacingValue["leading"].IsNumber()) {
        spacing.leading = spacingValue["leading"].GetDouble();
    }
    
    return spacing;
}

Alignment TemplateParser::parseAlignment(const std::string& alignmentString) {
    std::string lower = alignmentString;
    std::transform(lower.begin(), lower.end(), lower.begin(), ::tolower);
    
    if (lower == "left") return Alignment::LEFT;
    if (lower == "center") return Alignment::CENTER;
    if (lower == "right") return Alignment::RIGHT;
    if (lower == "justify") return Alignment::JUSTIFY;
    
    return Alignment::LEFT; // Default
}

std::string TemplateParser::alignmentToString(Alignment alignment) const {
    switch (alignment) {
        case Alignment::LEFT:
            return "left";
        case Alignment::CENTER:
            return "center";
        case Alignment::RIGHT:
            return "right";
        case Alignment::JUSTIFY:
            return "justify";
        default:
            return "left";
    }
}

void TemplateParser::addValidationError(const std::string& error) {
    m_validationErrors.push_back(error);
}

// Implementation of validation methods for structs

bool FontInfo::isValid() const {
    return !family.empty() && !style.empty() && size > 0.0;
}

bool ColorInfo::isValid() const {
    return red >= 0.0 && red <= 1.0 &&
           green >= 0.0 && green <= 1.0 &&
           blue >= 0.0 && blue <= 1.0 &&
           alpha >= 0.0 && alpha <= 1.0;
}

std::string ColorInfo::toHexString() const {
    int r = static_cast<int>(red * 255);
    int g = static_cast<int>(green * 255);
    int b = static_cast<int>(blue * 255);
    
    std::stringstream ss;
    ss << "#" << std::hex << std::uppercase
       << std::setfill('0') << std::setw(2) << r
       << std::setfill('0') << std::setw(2) << g
       << std::setfill('0') << std::setw(2) << b;
    
    return ss.str();
}

ColorInfo ColorInfo::fromHexString(const std::string& hex) {
    ColorInfo color = {0.0, 0.0, 0.0, 1.0};
    
    if (hex.length() == 7 && hex[0] == '#') {
        try {
            std::string rStr = hex.substr(1, 2);
            std::string gStr = hex.substr(3, 2);
            std::string bStr = hex.substr(5, 2);
            
            int r = std::stoi(rStr, nullptr, 16);
            int g = std::stoi(gStr, nullptr, 16);
            int b = std::stoi(bStr, nullptr, 16);
            
            color.red = r / 255.0;
            color.green = g / 255.0;
            color.blue = b / 255.0;
        } catch (...) {
            // Invalid hex string, return default
        }
    }
    
    return color;
}

bool SpacingInfo::isValid() const {
    return before >= 0.0 && after >= 0.0 && 
           left >= 0.0 && right >= 0.0 && leading > 0.0;
}

bool StyleDefinition::isValid() const {
    return !name.empty() && font.isValid() && 
           textColor.isValid() && spacing.isValid();
}

bool StyleTemplate::isValid() const {
    return !name.empty() && !styles.empty();
}

} // namespace InDesignAutoStyler
