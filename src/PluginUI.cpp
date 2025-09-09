#include "PluginUI.h"
#include "Logger.h"
#include "ErrorHandler.h"

namespace InDesignAutoStyler {

PluginUI::PluginUI(DocumentManager& documentManager, StyleManager& styleManager)
    : m_documentManager(documentManager), m_styleManager(styleManager), m_mainPanel(nullptr),
      m_sdkInitialized(false), m_initialized(false) {
    m_currentState = {};
}

PluginUI::~PluginUI() {
    cleanup();
}

bool PluginUI::initialize() {
    if (m_initialized) return true;
    if (!initializeSDK()) {
        HANDLE_ERROR(ErrorCode::UI_INITIALIZATION_ERROR, "Failed to initialize UI SDK");
        return false;
    }
    if (!createMainPanel()) return false;
    m_initialized = true;
    return true;
}

bool PluginUI::createMainPanel() {
    LOG_DEBUG("Creating main panel");
    // Simulated panel creation
    m_mainPanel = reinterpret_cast<IPanel*>(0x40);
    return createMainPanelWidgets();
}

bool PluginUI::showMainPanel() {
    LOG_DEBUG("Showing main panel");
    m_currentState.isVisible = true;
    return true;
}

bool PluginUI::hideMainPanel() {
    LOG_DEBUG("Hiding main panel");
    m_currentState.isVisible = false;
    return true;
}

bool PluginUI::togglePanel() {
    return m_currentState.isVisible ? hideMainPanel() : showMainPanel();
}

bool PluginUI::updateUIState(const UIState& state) {
    m_currentState = state;
    LOG_DEBUG("UI state updated");
    return true;
}

UIState PluginUI::getCurrentUIState() const {
    return m_currentState;
}

std::string PluginUI::showTemplateSelectionDialog() {
    LOG_INFO("Showing template selection dialog (simulated)");
    return "templates/default_template.json";
}

std::string PluginUI::showFileImportDialog() {
    LOG_INFO("Showing file import dialog (simulated)");
    return "sample.txt";
}

ExportOptions PluginUI::showExportDialog() {
    LOG_INFO("Showing export dialog (simulated)");
    ExportOptions opts{};
    opts.outputFormat = "PDF";
    opts.includeMarks = false;
    opts.includeBleeds = false;
    opts.quality = 80;
    opts.colorProfile = "sRGB";
    opts.embedFonts = true;
    opts.compressImages = true;
    return opts;
}

bool PluginUI::showStylePreviewDialog(const StyleTemplate& template_) {
    (void)template_;
    LOG_INFO("Showing style preview dialog (simulated)");
    return true;
}

void PluginUI::showErrorDialog(const std::string& title, const std::string& message) {
    LOG_ERROR("[Dialog] " + title + ": " + message);
}

void PluginUI::showInfoDialog(const std::string& title, const std::string& message) {
    LOG_INFO("[Dialog] " + title + ": " + message);
}

bool PluginUI::showConfirmationDialog(const std::string& title, const std::string& message) {
    LOG_INFO("[Confirm] " + title + ": " + message);
    return true;
}

void PluginUI::setEventHandler(const std::string& eventType, std::function<void(const UIEventData&)> handler) {
    m_eventHandlers[eventType] = std::move(handler);
}

void PluginUI::removeEventHandler(const std::string& eventType) {
    m_eventHandlers.erase(eventType);
}

bool PluginUI::updateTemplateList(const std::vector<std::string>& templates) {
    (void)templates;
    LOG_DEBUG("Template list updated");
    return true;
}

bool PluginUI::updateStyleList(const std::vector<std::string>& styles) {
    (void)styles;
    LOG_DEBUG("Style list updated");
    return true;
}

bool PluginUI::setLoadingState(bool isLoading, const std::string& message) {
    LOG_INFO(std::string("Loading State ") + (isLoading ? "ON" : "OFF") + ": " + message);
    return true;
}

bool PluginUI::setProgressValue(int value) {
    LOG_INFO("Progress: " + std::to_string(value) + "%");
    return true;
}

bool PluginUI::showProgressBar(bool show) {
    LOG_INFO(std::string("Progress bar ") + (show ? "shown" : "hidden"));
    return true;
}

IWidget* PluginUI::getWidget(const std::string& widgetId) const {
    auto it = m_widgets.find(widgetId);
    return it == m_widgets.end() ? nullptr : it->second;
}

bool PluginUI::setWidgetEnabled(const std::string& widgetId, bool enabled) {
    (void)widgetId; (void)enabled;
    return true;
}

bool PluginUI::setWidgetText(const std::string& widgetId, const std::string& text) {
    (void)widgetId; (void)text;
    return true;
}

std::string PluginUI::getWidgetText(const std::string& widgetId) const {
    (void)widgetId;
    return {};
}

bool PluginUI::setWidgetValue(const std::string& widgetId, int value) {
    (void)widgetId; (void)value;
    return true;
}

int PluginUI::getWidgetValue(const std::string& widgetId) const {
    (void)widgetId;
    return 0;
}

bool PluginUI::isWidgetChecked(const std::string& widgetId) const {
    (void)widgetId;
    return false;
}

bool PluginUI::setWidgetChecked(const std::string& widgetId, bool checked) {
    (void)widgetId; (void)checked;
    return true;
}

bool PluginUI::refreshUI() {
    LOG_DEBUG("Refreshing UI");
    return true;
}

void PluginUI::cleanup() {
    LOG_DEBUG("Cleaning up PluginUI");
    m_widgets.clear();
    m_eventHandlers.clear();
    m_initialized = false;
}

bool PluginUI::initializeSDK() {
    LOG_DEBUG("Initializing InDesign UI SDK (simulated)");
    m_sdkInitialized = true;
    return true;
}

bool PluginUI::createMainPanelWidgets() {
    LOG_DEBUG("Creating main panel widgets (simulated)");
    // Simulate a few widgets
    m_widgets["btnImport"] = reinterpret_cast<IWidget*>(0x50);
    m_widgets["btnApply"] = reinterpret_cast<IWidget*>(0x51);
    m_widgets["btnExport"] = reinterpret_cast<IWidget*>(0x52);
    return true;
}

bool PluginUI::createTemplateSelectionWidgets() { return true; }
bool PluginUI::createFileImportWidgets() { return true; }
bool PluginUI::createStyleApplicationWidgets() { return true; }
bool PluginUI::createExportWidgets() { return true; }

void PluginUI::handleButtonClick(const std::string& buttonId) {
    LOG_DEBUG("Button clicked: " + buttonId);
}

void PluginUI::handleTextFieldChange(const std::string& fieldId) {
    LOG_DEBUG("Text field changed: " + fieldId);
}

void PluginUI::handleListBoxSelection(const std::string& listId) {
    LOG_DEBUG("List selection: " + listId);
}

void PluginUI::handleCheckBoxChange(const std::string& checkId) {
    LOG_DEBUG("Check changed: " + checkId);
}

std::string PluginUI::getWidgetId(IWidget* /*widget*/) const { return {}; }

} // namespace InDesignAutoStyler


