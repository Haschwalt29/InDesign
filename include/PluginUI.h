#pragma once

#include <string>
#include <vector>
#include <functional>
#include <memory>
#include "TemplateParser.h"
#include "DocumentManager.h"
#include "StyleManager.h"

// Forward declarations for InDesign SDK UI types
typedef void* IPanel;
typedef void* IWidget;
typedef void* IButton;
typedef void* ITextField;
typedef void* IListBox;
typedef void* ICheckBox;
typedef void* IComboBox;

namespace InDesignAutoStyler {

/**
 * @brief Structure representing UI event data
 */
struct UIEventData {
    std::string eventType;
    std::string widgetId;
    std::string data;
    int value;
};

/**
 * @brief Structure representing UI state
 */
struct UIState {
    bool isVisible;
    bool isEnabled;
    std::string currentTemplate;
    std::string currentDocument;
    bool hasSelection;
    std::vector<std::string> availableTemplates;
    std::vector<std::string> availableStyles;
};

/**
 * @brief Plugin UI class for managing the InDesign plugin interface
 * 
 * Provides functionality to create and manage the plugin's user interface
 * within InDesign, including panels, dialogs, and user interactions.
 */
class PluginUI {
public:
    /**
     * @brief Constructor
     * @param documentManager Reference to the document manager
     * @param styleManager Reference to the style manager
     */
    PluginUI(DocumentManager& documentManager, StyleManager& styleManager);

    /**
     * @brief Destructor
     */
    ~PluginUI();

    /**
     * @brief Initialize the plugin UI
     * @return True if successful, false otherwise
     */
    bool initialize();

    /**
     * @brief Create the main plugin panel
     * @return True if successful, false otherwise
     */
    bool createMainPanel();

    /**
     * @brief Show the main panel
     * @return True if successful, false otherwise
     */
    bool showMainPanel();

    /**
     * @brief Hide the main panel
     * @return True if successful, false otherwise
     */
    bool hideMainPanel();

    /**
     * @brief Toggle panel visibility
     * @return True if successful, false otherwise
     */
    bool togglePanel();

    /**
     * @brief Update the UI state
     * @param state New UI state
     * @return True if successful, false otherwise
     */
    bool updateUIState(const UIState& state);

    /**
     * @brief Get current UI state
     * @return Current UI state
     */
    UIState getCurrentUIState() const;

    /**
     * @brief Show template selection dialog
     * @return Selected template path, or empty string if cancelled
     */
    std::string showTemplateSelectionDialog();

    /**
     * @brief Show file import dialog
     * @return Selected file path, or empty string if cancelled
     */
    std::string showFileImportDialog();

    /**
     * @brief Show export dialog
     * @return Export options, or empty if cancelled
     */
    ExportOptions showExportDialog();

    /**
     * @brief Show style preview dialog
     * @param template The template to preview
     * @return True if user confirmed, false if cancelled
     */
    bool showStylePreviewDialog(const StyleTemplate& template);

    /**
     * @brief Show error dialog
     * @param title Dialog title
     * @param message Error message
     */
    void showErrorDialog(const std::string& title, const std::string& message);

    /**
     * @brief Show information dialog
     * @param title Dialog title
     * @param message Information message
     */
    void showInfoDialog(const std::string& title, const std::string& message);

    /**
     * @brief Show confirmation dialog
     * @param title Dialog title
     * @param message Confirmation message
     * @return True if user confirmed, false otherwise
     */
    bool showConfirmationDialog(const std::string& title, const std::string& message);

    /**
     * @brief Set event handler for UI events
     * @param eventType Type of event to handle
     * @param handler Function to call when event occurs
     */
    void setEventHandler(const std::string& eventType, 
                        std::function<void(const UIEventData&)> handler);

    /**
     * @brief Remove event handler
     * @param eventType Type of event to remove handler for
     */
    void removeEventHandler(const std::string& eventType);

    /**
     * @brief Update template list in UI
     * @param templates Vector of template names
     * @return True if successful, false otherwise
     */
    bool updateTemplateList(const std::vector<std::string>& templates);

    /**
     * @brief Update style list in UI
     * @param styles Vector of style names
     * @return True if successful, false otherwise
     */
    bool updateStyleList(const std::vector<std::string>& styles);

    /**
     * @brief Set loading state
     * @param isLoading True if loading, false otherwise
     * @param message Loading message
     * @return True if successful, false otherwise
     */
    bool setLoadingState(bool isLoading, const std::string& message = "Loading...");

    /**
     * @brief Set progress bar value
     * @param value Progress value (0-100)
     * @return True if successful, false otherwise
     */
    bool setProgressValue(int value);

    /**
     * @brief Show progress bar
     * @param show True to show, false to hide
     * @return True if successful, false otherwise
     */
    bool showProgressBar(bool show);

    /**
     * @brief Get widget by ID
     * @param widgetId Widget identifier
     * @return Pointer to widget, or nullptr if not found
     */
    IWidget* getWidget(const std::string& widgetId) const;

    /**
     * @brief Enable/disable widget
     * @param widgetId Widget identifier
     * @param enabled True to enable, false to disable
     * @return True if successful, false otherwise
     */
    bool setWidgetEnabled(const std::string& widgetId, bool enabled);

    /**
     * @brief Set widget text
     * @param widgetId Widget identifier
     * @param text Text to set
     * @return True if successful, false otherwise
     */
    bool setWidgetText(const std::string& widgetId, const std::string& text);

    /**
     * @brief Get widget text
     * @param widgetId Widget identifier
     * @return Widget text
     */
    std::string getWidgetText(const std::string& widgetId) const;

    /**
     * @brief Set widget value
     * @param widgetId Widget identifier
     * @param value Value to set
     * @return True if successful, false otherwise
     */
    bool setWidgetValue(const std::string& widgetId, int value);

    /**
     * @brief Get widget value
     * @param widgetId Widget identifier
     * @return Widget value
     */
    int getWidgetValue(const std::string& widgetId) const;

    /**
     * @brief Check if widget is checked (for checkboxes)
     * @param widgetId Widget identifier
     * @return True if checked, false otherwise
     */
    bool isWidgetChecked(const std::string& widgetId) const;

    /**
     * @brief Set widget checked state
     * @param widgetId Widget identifier
     * @param checked True to check, false to uncheck
     * @return True if successful, false otherwise
     */
    bool setWidgetChecked(const std::string& widgetId, bool checked);

    /**
     * @brief Refresh the entire UI
     * @return True if successful, false otherwise
     */
    bool refreshUI();

    /**
     * @brief Cleanup UI resources
     */
    void cleanup();

private:
    /**
     * @brief Initialize InDesign SDK for UI
     * @return True if successful, false otherwise
     */
    bool initializeSDK();

    /**
     * @brief Create main panel widgets
     * @return True if successful, false otherwise
     */
    bool createMainPanelWidgets();

    /**
     * @brief Create template selection widgets
     * @return True if successful, false otherwise
     */
    bool createTemplateSelectionWidgets();

    /**
     * @brief Create file import widgets
     * @return True if successful, false otherwise
     */
    bool createFileImportWidgets();

    /**
     * @brief Create style application widgets
     * @return True if successful, false otherwise
     */
    bool createStyleApplicationWidgets();

    /**
     * @brief Create export widgets
     * @return True if successful, false otherwise
     */
    bool createExportWidgets();

    /**
     * @brief Handle button click events
     * @param buttonId Button identifier
     */
    void handleButtonClick(const std::string& buttonId);

    /**
     * @brief Handle text field change events
     * @param fieldId Field identifier
     */
    void handleTextFieldChange(const std::string& fieldId);

    /**
     * @brief Handle list box selection events
     * @param listId List identifier
     */
    void handleListBoxSelection(const std::string& listId);

    /**
     * @brief Handle check box change events
     * @param checkId Check box identifier
     */
    void handleCheckBoxChange(const std::string& checkId);

    /**
     * @brief Get widget ID from InDesign widget
     * @param widget InDesign widget pointer
     * @return Widget ID string
     */
    std::string getWidgetId(IWidget* widget) const;

    DocumentManager& m_documentManager;
    StyleManager& m_styleManager;
    IPanel* m_mainPanel;
    std::map<std::string, IWidget*> m_widgets;
    std::map<std::string, std::function<void(const UIEventData&)>> m_eventHandlers;
    UIState m_currentState;
    bool m_sdkInitialized;
    bool m_initialized;
};

} // namespace InDesignAutoStyler
