#include "StyleManager.h"
#include "ErrorHandler.h"
#include "Logger.h"
#include <algorithm>
#include <sstream>

namespace InDesignAutoStyler {

StyleManager::StyleManager(DocumentManager& documentManager)
    : m_documentManager(documentManager), m_sdkInitialized(false) {
    if (!initializeSDK()) {
        LOG_ERROR("Failed to initialize InDesign SDK in StyleManager");
    }
}

StyleManager::~StyleManager() {
    cleanupSDK();
}

StyleApplicationResult StyleManager::applyTemplate(const StyleTemplate& template_, const StyleApplicationOptions& options) {
    StyleApplicationResult result{};
    result.success = false;

    if (!m_sdkInitialized) {
        HANDLE_ERROR(ErrorCode::SDK_ERROR, "InDesign SDK not initialized");
        return result;
    }

    if (!m_documentManager.hasDocument()) {
        HANDLE_ERROR(ErrorCode::INVALID_DOCUMENT_STATE, "No document open to apply styles");
        return result;
    }

    try {
        // Get all paragraphs from all text frames
        std::vector<IParagraph*> allParagraphs;
        for (auto* frame : m_documentManager.getTextFrames()) {
            auto paragraphs = m_documentManager.getParagraphs(frame);
            allParagraphs.insert(allParagraphs.end(), paragraphs.begin(), paragraphs.end());
        }

        auto subResult = applyStylesToParagraphs(allParagraphs, template_, options);
        result = subResult;
    } catch (const std::exception& e) {
        HANDLE_EXCEPTION(e);
        result.success = false;
    }

    return result;
}

StyleApplicationResult StyleManager::applyStylesToParagraphs(const std::vector<IParagraph*>& paragraphs,
                                                            const StyleTemplate& template_,
                                                            const StyleApplicationOptions& options) {
    StyleApplicationResult result{};
    result.success = true;
    result.stylesApplied = 0;
    result.stylesSkipped = 0;
    result.errors = 0;

    if (paragraphs.empty()) {
        LOG_WARNING("No paragraphs found to apply styles");
        return result;
    }

    try {
        // Ensure required styles exist (simulate creation)
        for (const auto& [styleName, styleDef] : template_.styles) {
            if (!paragraphStyleExists(styleName)) {
                if (options.createMissingStyles) {
                    if (createParagraphStyle(styleDef) != nullptr) {
                        result.appliedStyles.push_back(styleName);
                    } else {
                        ++result.errors;
                        result.errorMessages.push_back("Failed to create style: " + styleName);
                    }
                } else {
                    ++result.stylesSkipped;
                }
            }
        }

        // Apply styles based on detection or mapping
        for (auto* paragraph : paragraphs) {
            std::string detected = detectParagraphType(paragraph);
            std::string targetStyle = detected;

            // Apply mapping override if provided
            for (const auto& mapping : m_styleMappings) {
                if (mapping.sourceStyle == detected) {
                    targetStyle = mapping.targetStyle;
                    break;
                }
            }

            auto it = template_.styles.find(targetStyle);
            if (it == template_.styles.end()) {
                ++result.stylesSkipped;
                continue;
            }

            IParagraphStyle* style = getParagraphStyle(targetStyle);
            if (!style) {
                style = createParagraphStyle(it->second);
            }

            if (!style) {
                ++result.errors;
                result.errorMessages.push_back("Unable to obtain paragraph style: " + targetStyle);
                continue;
            }

            if (options.previewMode) {
                // In preview mode, do not actually apply, just count
                ++result.stylesApplied;
                continue;
            }

            if (applyParagraphStyle(paragraph, style)) {
                ++result.stylesApplied;
            } else {
                ++result.errors;
                result.errorMessages.push_back("Failed to apply style: " + targetStyle);
            }
        }
    } catch (const std::exception& e) {
        HANDLE_EXCEPTION(e);
        result.success = false;
        return result;
    }

    result.success = (result.errors == 0);
    return result;
}

IParagraphStyle* StyleManager::createParagraphStyle(const StyleDefinition& styleDef) {
    if (!styleDef.isValid()) {
        HANDLE_ERROR(ErrorCode::INVALID_STYLE_DEFINITION, "Invalid style definition for: " + styleDef.name);
        return nullptr;
    }

    // Simulate style creation and property application
    LOG_DEBUG("Creating paragraph style: " + styleDef.name);
    applyFontProperties(nullptr, styleDef.font);
    applyColorProperties(nullptr, styleDef.textColor);
    applySpacingProperties(nullptr, styleDef.spacing);
    applyAlignment(nullptr, styleDef.alignment);
    if (styleDef.hasNumbering) {
        applyNumbering(reinterpret_cast<IParagraphStyle*>(0x30), styleDef.numberingFormat, styleDef.numberingStart);
    }

    // Return a dummy style pointer
    return reinterpret_cast<IParagraphStyle*>(0x20);
}

ICharacterStyle* StyleManager::createCharacterStyle(const StyleDefinition& styleDef) {
    if (!styleDef.isValid()) {
        HANDLE_ERROR(ErrorCode::INVALID_STYLE_DEFINITION, "Invalid character style definition for: " + styleDef.name);
        return nullptr;
    }
    LOG_DEBUG("Creating character style: " + styleDef.name);
    applyFontProperties(nullptr, styleDef.font);
    applyColorProperties(nullptr, styleDef.textColor);
    return reinterpret_cast<ICharacterStyle*>(0x21);
}

bool StyleManager::applyParagraphStyle(IParagraph* /*paragraph*/, IParagraphStyle* /*style*/) {
    // Simulate success
    return true;
}

bool StyleManager::applyCharacterStyle(ITextRange* /*textRange*/, ICharacterStyle* /*style*/) {
    // Simulate success
    return true;
}

std::vector<StyleMapping> StyleManager::autoDetectStyles(const std::vector<IParagraph*>& paragraphs) {
    std::vector<StyleMapping> mappings;
    mappings.reserve(paragraphs.size());
    for (auto* p : paragraphs) {
        StyleMapping m;
        m.sourceStyle = detectParagraphType(p);
        m.targetStyle = m.sourceStyle;
        m.confidence = 0.8;
        mappings.push_back(m);
    }
    return mappings;
}

std::vector<std::string> StyleManager::getExistingParagraphStyles() const {
    // Simulated list
    return {"paragraph", "heading1", "heading2"};
}

std::vector<std::string> StyleManager::getExistingCharacterStyles() const {
    // Simulated list
    return {"emphasis", "strong"};
}

bool StyleManager::paragraphStyleExists(const std::string& styleName) const {
    auto styles = getExistingParagraphStyles();
    return std::find(styles.begin(), styles.end(), styleName) != styles.end();
}

bool StyleManager::characterStyleExists(const std::string& styleName) const {
    auto styles = getExistingCharacterStyles();
    return std::find(styles.begin(), styles.end(), styleName) != styles.end();
}

IParagraphStyle* StyleManager::getParagraphStyle(const std::string& styleName) const {
    if (paragraphStyleExists(styleName)) {
        return reinterpret_cast<IParagraphStyle*>(0x22);
    }
    return nullptr;
}

ICharacterStyle* StyleManager::getCharacterStyle(const std::string& styleName) const {
    if (characterStyleExists(styleName)) {
        return reinterpret_cast<ICharacterStyle*>(0x23);
    }
    return nullptr;
}

bool StyleManager::updateParagraphStyle(const std::string& styleName, const StyleDefinition& styleDef) {
    if (!paragraphStyleExists(styleName)) return false;
    LOG_DEBUG("Updating paragraph style: " + styleName);
    (void)styleDef;
    return true;
}

bool StyleManager::updateCharacterStyle(const std::string& styleName, const StyleDefinition& styleDef) {
    if (!characterStyleExists(styleName)) return false;
    LOG_DEBUG("Updating character style: " + styleName);
    (void)styleDef;
    return true;
}

bool StyleManager::deleteParagraphStyle(const std::string& styleName) {
    LOG_DEBUG("Deleting paragraph style: " + styleName);
    return true;
}

bool StyleManager::deleteCharacterStyle(const std::string& styleName) {
    LOG_DEBUG("Deleting character style: " + styleName);
    return true;
}

bool StyleManager::loadStyleMappings(const std::string& /*filePath*/) {
    // Simulate empty mappings loaded
    m_styleMappings.clear();
    return true;
}

bool StyleManager::saveStyleMappings(const std::string& /*filePath*/) {
    // Simulate save success
    return true;
}

void StyleManager::clearStyleMappings() {
    m_styleMappings.clear();
}

const std::vector<StyleMapping>& StyleManager::getStyleMappings() const {
    return m_styleMappings;
}

std::string StyleManager::previewStyleApplication(const StyleTemplate& template_, const StyleApplicationOptions& options) {
    std::ostringstream oss;
    oss << "Preview Style Application\n";
    oss << "Template: " << template_.name << "\n";
    oss << "Styles available: " << template_.styles.size() << "\n";
    oss << "Overwrite: " << (options.overwriteExistingStyles ? "true" : "false") << ", CreateMissing: "
        << (options.createMissingStyles ? "true" : "false") << ", ApplyToSelection: "
        << (options.applyToSelection ? "true" : "false") << "\n";
    return oss.str();
}

bool StyleManager::initializeSDK() {
    LOG_DEBUG("Initializing InDesign SDK for StyleManager");
    m_sdkInitialized = true; // Simulated
    return true;
}

void StyleManager::cleanupSDK() {
    LOG_DEBUG("Cleaning up InDesign SDK for StyleManager");
    m_sdkInitialized = false;
}

bool StyleManager::applyFontProperties(void* /*style*/, const FontInfo& fontInfo) {
    LOG_DEBUG("Applying font: " + fontInfo.family + ", style: " + fontInfo.style + ", size: " + std::to_string(fontInfo.size));
    return true;
}

bool StyleManager::applyColorProperties(void* /*style*/, const ColorInfo& colorInfo) {
    LOG_DEBUG("Applying color RGBa: (" + std::to_string(colorInfo.red) + ", " + std::to_string(colorInfo.green) + ", " +
              std::to_string(colorInfo.blue) + ", " + std::to_string(colorInfo.alpha) + ")");
    return true;
}

bool StyleManager::applySpacingProperties(void* /*style*/, const SpacingInfo& spacingInfo) {
    LOG_DEBUG("Applying spacing before/after/leading: " + std::to_string(spacingInfo.before) + "/" +
              std::to_string(spacingInfo.after) + "/" + std::to_string(spacingInfo.leading));
    return true;
}

bool StyleManager::applyAlignment(void* /*style*/, Alignment alignment) {
    LOG_DEBUG("Applying alignment: " + std::to_string(static_cast<int>(alignment)));
    return true;
}

bool StyleManager::applyNumbering(IParagraphStyle* /*style*/, const std::string& numberingFormat, int startNumber) {
    LOG_DEBUG("Applying numbering format: " + numberingFormat + ", start: " + std::to_string(startNumber));
    return true;
}

std::string StyleManager::detectParagraphType(IParagraph* paragraph) const {
    (void)paragraph;
    // Simulate detection based on dummy heuristic
    static int counter = 0;
    ++counter;
    if (counter % 5 == 1) return "heading1";
    return "paragraph";
}

std::string StyleManager::getParagraphText(IParagraph* /*paragraph*/) const {
    return "Simulated paragraph text";
}

} // namespace InDesignAutoStyler


