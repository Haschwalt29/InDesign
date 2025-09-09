#pragma once

#include <string>
#include <map>
#include <vector>
#include <memory>
#include "TemplateParser.h"
#include "DocumentManager.h"

// Forward declarations for InDesign SDK types
typedef void* IParagraph;
typedef void* ITextRange;
typedef void* ITextFrame;
typedef void* ICharacterStyle;
typedef void* IParagraphStyle;

namespace InDesignAutoStyler {

/**
 * @brief Structure representing style application options
 */
struct StyleApplicationOptions {
    bool overwriteExistingStyles;
    bool createMissingStyles;
    bool applyToSelection;
    bool previewMode;
    std::string styleMappingFile; // JSON file for custom style mappings
};

/**
 * @brief Structure representing style application result
 */
struct StyleApplicationResult {
    bool success;
    int stylesApplied;
    int stylesSkipped;
    int errors;
    std::vector<std::string> errorMessages;
    std::vector<std::string> appliedStyles;
};

/**
 * @brief Structure representing a style mapping
 */
struct StyleMapping {
    std::string sourceStyle;
    std::string targetStyle;
    double confidence; // 0.0 to 1.0 for auto-detection confidence
};

/**
 * @brief Style manager class for applying styles to documents
 * 
 * Provides functionality to apply style templates to InDesign documents,
 * create and manage paragraph and character styles, and handle style
 * application with various options.
 */
class StyleManager {
public:
    /**
     * @brief Constructor
     * @param documentManager Reference to the document manager
     */
    explicit StyleManager(DocumentManager& documentManager);

    /**
     * @brief Destructor
     */
    ~StyleManager();

    /**
     * @brief Apply a style template to the current document
     * @param template The style template to apply
     * @param options Style application options
     * @return Result of the style application
     */
    StyleApplicationResult applyTemplate(const StyleTemplate& template, 
                                       const StyleApplicationOptions& options = StyleApplicationOptions{});

    /**
     * @brief Apply styles to specific paragraphs
     * @param paragraphs Vector of paragraphs to apply styles to
     * @param template The style template to apply
     * @param options Style application options
     * @return Result of the style application
     */
    StyleApplicationResult applyStylesToParagraphs(const std::vector<IParagraph*>& paragraphs,
                                                 const StyleTemplate& template,
                                                 const StyleApplicationOptions& options = StyleApplicationOptions{});

    /**
     * @brief Create a paragraph style
     * @param styleDef Style definition
     * @return Pointer to created style, or nullptr if failed
     */
    IParagraphStyle* createParagraphStyle(const StyleDefinition& styleDef);

    /**
     * @brief Create a character style
     * @param styleDef Style definition
     * @return Pointer to created style, or nullptr if failed
     */
    ICharacterStyle* createCharacterStyle(const StyleDefinition& styleDef);

    /**
     * @brief Apply a paragraph style to a paragraph
     * @param paragraph The paragraph to apply style to
     * @param style The style to apply
     * @return True if successful, false otherwise
     */
    bool applyParagraphStyle(IParagraph* paragraph, IParagraphStyle* style);

    /**
     * @brief Apply a character style to a text range
     * @param textRange The text range to apply style to
     * @param style The style to apply
     * @return True if successful, false otherwise
     */
    bool applyCharacterStyle(ITextRange* textRange, ICharacterStyle* style);

    /**
     * @brief Auto-detect paragraph styles based on content
     * @param paragraphs Vector of paragraphs to analyze
     * @return Vector of style mappings with confidence scores
     */
    std::vector<StyleMapping> autoDetectStyles(const std::vector<IParagraph*>& paragraphs);

    /**
     * @brief Get existing paragraph styles in the document
     * @return Vector of paragraph style names
     */
    std::vector<std::string> getExistingParagraphStyles() const;

    /**
     * @brief Get existing character styles in the document
     * @return Vector of character style names
     */
    std::vector<std::string> getExistingCharacterStyles() const;

    /**
     * @brief Check if a paragraph style exists
     * @param styleName Name of the style
     * @return True if exists, false otherwise
     */
    bool paragraphStyleExists(const std::string& styleName) const;

    /**
     * @brief Check if a character style exists
     * @param styleName Name of the style
     * @return True if exists, false otherwise
     */
    bool characterStyleExists(const std::string& styleName) const;

    /**
     * @brief Get paragraph style by name
     * @param styleName Name of the style
     * @return Pointer to style, or nullptr if not found
     */
    IParagraphStyle* getParagraphStyle(const std::string& styleName) const;

    /**
     * @brief Get character style by name
     * @param styleName Name of the style
     * @return Pointer to style, or nullptr if not found
     */
    ICharacterStyle* getCharacterStyle(const std::string& styleName) const;

    /**
     * @brief Update an existing paragraph style
     * @param styleName Name of the style to update
     * @param styleDef New style definition
     * @return True if successful, false otherwise
     */
    bool updateParagraphStyle(const std::string& styleName, const StyleDefinition& styleDef);

    /**
     * @brief Update an existing character style
     * @param styleName Name of the style to update
     * @param styleDef New style definition
     * @return True if successful, false otherwise
     */
    bool updateCharacterStyle(const std::string& styleName, const StyleDefinition& styleDef);

    /**
     * @brief Delete a paragraph style
     * @param styleName Name of the style to delete
     * @return True if successful, false otherwise
     */
    bool deleteParagraphStyle(const std::string& styleName);

    /**
     * @brief Delete a character style
     * @param styleName Name of the style to delete
     * @return True if successful, false otherwise
     */
    bool deleteCharacterStyle(const std::string& styleName);

    /**
     * @brief Load style mappings from file
     * @param filePath Path to the mapping file
     * @return True if successful, false otherwise
     */
    bool loadStyleMappings(const std::string& filePath);

    /**
     * @brief Save style mappings to file
     * @param filePath Path to save the mapping file
     * @return True if successful, false otherwise
     */
    bool saveStyleMappings(const std::string& filePath);

    /**
     * @brief Clear all style mappings
     */
    void clearStyleMappings();

    /**
     * @brief Get style mappings
     * @return Vector of style mappings
     */
    const std::vector<StyleMapping>& getStyleMappings() const;

    /**
     * @brief Preview style application without actually applying
     * @param template The style template to preview
     * @param options Style application options
     * @return Preview information
     */
    std::string previewStyleApplication(const StyleTemplate& template,
                                      const StyleApplicationOptions& options = StyleApplicationOptions{});

private:
    /**
     * @brief Initialize InDesign SDK for styling
     * @return True if successful, false otherwise
     */
    bool initializeSDK();

    /**
     * @brief Cleanup InDesign SDK
     */
    void cleanupSDK();

    /**
     * @brief Apply font properties to a style
     * @param style The style to apply font to
     * @param fontInfo Font information
     * @return True if successful, false otherwise
     */
    bool applyFontProperties(void* style, const FontInfo& fontInfo);

    /**
     * @brief Apply color properties to a style
     * @param style The style to apply color to
     * @param colorInfo Color information
     * @return True if successful, false otherwise
     */
    bool applyColorProperties(void* style, const ColorInfo& colorInfo);

    /**
     * @brief Apply spacing properties to a style
     * @param style The style to apply spacing to
     * @param spacingInfo Spacing information
     * @return True if successful, false otherwise
     */
    bool applySpacingProperties(void* style, const SpacingInfo& spacingInfo);

    /**
     * @brief Apply alignment to a style
     * @param style The style to apply alignment to
     * @param alignment Alignment value
     * @return True if successful, false otherwise
     */
    bool applyAlignment(void* style, Alignment alignment);

    /**
     * @brief Apply numbering to a paragraph style
     * @param style The paragraph style to apply numbering to
     * @param numberingFormat Numbering format string
     * @param startNumber Starting number
     * @return True if successful, false otherwise
     */
    bool applyNumbering(IParagraphStyle* style, const std::string& numberingFormat, int startNumber);

    /**
     * @brief Detect paragraph type based on content
     * @param paragraph The paragraph to analyze
     * @return Detected style name
     */
    std::string detectParagraphType(IParagraph* paragraph) const;

    /**
     * @brief Get text content from paragraph
     * @param paragraph The paragraph to get text from
     * @return Text content
     */
    std::string getParagraphText(IParagraph* paragraph) const;

    DocumentManager& m_documentManager;
    std::vector<StyleMapping> m_styleMappings;
    bool m_sdkInitialized;
};

} // namespace InDesignAutoStyler
