#include "Logger.h"
#include "ErrorHandler.h"
#include "TemplateParser.h"
#include "DocumentManager.h"
#include "StyleManager.h"
#include "PluginUI.h"
#include <iostream>

using namespace InDesignAutoStyler;

int main(int argc, char** argv) {
    (void)argc; (void)argv;
    Logger::getInstance().initialize("InDesignAutoStyler.log", LogLevel::DEBUG);

    try {
        TemplateParser parser;
        StyleTemplate tmpl = TemplateParser::createDefaultTemplate();

        DocumentManager docManager;
        StyleManager styleManager(docManager);
        PluginUI ui(docManager, styleManager);
        ui.initialize();

        ImportOptions importOpts{};
        importOpts.createTextFrames = true;
        docManager.createNewDocument(612.0, 792.0);
        docManager.importTextContent("Heading\nParagraph 1.\nParagraph 2.");

        StyleApplicationOptions applyOpts{};
        applyOpts.createMissingStyles = true;
        applyOpts.previewMode = true;
        auto preview = styleManager.previewStyleApplication(tmpl, applyOpts);
        LOG_INFO(preview);

        applyOpts.previewMode = false;
        auto result = styleManager.applyTemplate(tmpl, applyOpts);
        if (!result.success) {
            LOG_ERROR("Style application completed with errors");
        } else {
            LOG_INFO("Styles applied: " + std::to_string(result.stylesApplied));
        }

        ExportOptions exportOpts{};
        exportOpts.outputFormat = "PDF";
        docManager.exportToPDF("output.pdf", exportOpts);

        LOG_INFO("InDesign AutoStyler demo run complete.");
        return 0;
    } catch (const std::exception& e) {
        HANDLE_EXCEPTION(e);
        return 1;
    }
}


