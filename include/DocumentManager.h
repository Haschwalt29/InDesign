#pragma once

#include <string>
#include <vector>
#include <memory>
#include "TemplateParser.h"

// Forward declarations for InDesign SDK types
// These would be actual InDesign SDK types in a real implementation
typedef void* IDocument;
typedef void* ITextFrame;
typedef void* IParagraph;
typedef void* ITextRange;

namespace InDesignAutoStyler {

/**
 * @brief Structure representing document import options
 */
struct ImportOptions {
    bool preserveFormatting;
    bool autoDetectStyles;
    bool createTextFrames;
    double marginTop;
    double marginBottom;
    double marginLeft;
    double marginRight;
    std::string defaultFont;
    double defaultFontSize;
};

/**
 * @brief Structure representing document export options
 */
struct ExportOptions {
    std::string outputFormat; // "PDF", "INDD", "IDML"
    bool includeMarks;
    bool includeBleeds;
    int quality; // 1-100 for PDF quality
    std::string colorProfile;
    bool embedFonts;
    bool compressImages;
};

/**
 * @brief Structure representing document statistics
 */
struct DocumentStats {
    int pageCount;
    int textFrameCount;
    int paragraphCount;
    int characterCount;
    std::string documentName;
    std::string filePath;
    double fileSizeBytes;
};

/**
 * @brief Document manager class for handling file operations
 * 
 * Provides functionality to import various file formats into InDesign,
 * export documents, and manage document state.
 */
class DocumentManager {
public:
    /**
     * @brief Constructor
     */
    DocumentManager();

    /**
     * @brief Destructor
     */
    ~DocumentManager();

    /**
     * @brief Import a document from file
     * @param filePath Path to the file to import
     * @param options Import options
     * @return True if successful, false otherwise
     */
    bool importDocument(const std::string& filePath, const ImportOptions& options = ImportOptions{});

    /**
     * @brief Import text content from string
     * @param content Text content to import
     * @param options Import options
     * @return True if successful, false otherwise
     */
    bool importTextContent(const std::string& content, const ImportOptions& options = ImportOptions{});

    /**
     * @brief Export document to PDF
     * @param outputPath Path for the output PDF file
     * @param options Export options
     * @return True if successful, false otherwise
     */
    bool exportToPDF(const std::string& outputPath, const ExportOptions& options = ExportOptions{});

    /**
     * @brief Save document as InDesign file
     * @param outputPath Path for the output INDD file
     * @return True if successful, false otherwise
     */
    bool saveAsInDesign(const std::string& outputPath);

    /**
     * @brief Save document as IDML (InDesign Markup Language)
     * @param outputPath Path for the output IDML file
     * @return True if successful, false otherwise
     */
    bool saveAsIDML(const std::string& outputPath);

    /**
     * @brief Get the current document
     * @return Pointer to the current document, or nullptr if none
     */
    IDocument* getCurrentDocument() const;

    /**
     * @brief Check if a document is currently open
     * @return True if a document is open
     */
    bool hasDocument() const;

    /**
     * @brief Close the current document
     * @return True if successful, false otherwise
     */
    bool closeDocument();

    /**
     * @brief Create a new document
     * @param width Document width
     * @param height Document height
     * @param units Units for width/height ("pt", "in", "mm", "cm")
     * @return True if successful, false otherwise
     */
    bool createNewDocument(double width, double height, const std::string& units = "pt");

    /**
     * @brief Get document statistics
     * @return Document statistics
     */
    DocumentStats getDocumentStats() const;

    /**
     * @brief Get all text frames in the document
     * @return Vector of text frame pointers
     */
    std::vector<ITextFrame*> getTextFrames() const;

    /**
     * @brief Get all paragraphs in a text frame
     * @param textFrame The text frame to get paragraphs from
     * @return Vector of paragraph pointers
     */
    std::vector<IParagraph*> getParagraphs(ITextFrame* textFrame) const;

    /**
     * @brief Get text content from a text frame
     * @param textFrame The text frame to get text from
     * @return Text content
     */
    std::string getTextContent(ITextFrame* textFrame) const;

    /**
     * @brief Set text content in a text frame
     * @param textFrame The text frame to set text in
     * @param content The text content
     * @return True if successful, false otherwise
     */
    bool setTextContent(ITextFrame* textFrame, const std::string& content);

    /**
     * @brief Check if file format is supported for import
     * @param filePath Path to the file
     * @return True if supported, false otherwise
     */
    bool isSupportedImportFormat(const std::string& filePath) const;

    /**
     * @brief Get supported import formats
     * @return Vector of supported file extensions
     */
    std::vector<std::string> getSupportedImportFormats() const;

    /**
     * @brief Get file size in bytes
     * @param filePath Path to the file
     * @return File size in bytes, or -1 if error
     */
    long long getFileSize(const std::string& filePath) const;

    /**
     * @brief Check if file exists
     * @param filePath Path to the file
     * @return True if file exists, false otherwise
     */
    bool fileExists(const std::string& filePath) const;

private:
    /**
     * @brief Initialize InDesign SDK
     * @return True if successful, false otherwise
     */
    bool initializeSDK();

    /**
     * @brief Cleanup InDesign SDK
     */
    void cleanupSDK();

    /**
     * @brief Import text file
     * @param filePath Path to the text file
     * @param options Import options
     * @return True if successful, false otherwise
     */
    bool importTextFile(const std::string& filePath, const ImportOptions& options);

    /**
     * @brief Import DOCX file
     * @param filePath Path to the DOCX file
     * @param options Import options
     * @return True if successful, false otherwise
     */
    bool importDOCXFile(const std::string& filePath, const ImportOptions& options);

    /**
     * @brief Import PDF file
     * @param filePath Path to the PDF file
     * @param options Import options
     * @return True if successful, false otherwise
     */
    bool importPDFFile(const std::string& filePath, const ImportOptions& options);

    /**
     * @brief Create text frame for content
     * @param content Text content
     * @param options Import options
     * @return Pointer to created text frame, or nullptr if failed
     */
    ITextFrame* createTextFrame(const std::string& content, const ImportOptions& options);

    /**
     * @brief Get file extension from path
     * @param filePath Path to the file
     * @return File extension in lowercase
     */
    std::string getFileExtension(const std::string& filePath) const;

    IDocument* m_currentDocument;
    bool m_sdkInitialized;
    std::vector<std::string> m_supportedFormats;
};

} // namespace InDesignAutoStyler
