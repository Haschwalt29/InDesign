# InDesign AutoStyler Plugin

A powerful cross-platform Adobe InDesign plugin that automatically applies pre-defined document styles to unformatted content, streamlining the document creation process.

## 🚀 Features

- **Automatic Style Application**: Import unformatted content and apply custom styles automatically
- **Multi-format Support**: Import from `.txt`, `.docx`, and `.pdf` files
- **Customizable Templates**: Define styles using JSON configuration files
- **Real-time Preview**: See style changes applied instantly in InDesign
- **Cross-platform**: Works on both Windows and macOS
- **Export Options**: Export styled documents as PDF or packaged InDesign files
- **Template Management**: Save and reuse style templates

## 📋 Requirements

- Adobe InDesign 2023 or later
- Windows 10/11 or macOS 10.15+
- Visual Studio 2019+ (Windows) or Xcode 12+ (macOS)
- CMake 3.20+
- Adobe InDesign SDK

## 🛠️ Installation

### Prerequisites

1. **Install Adobe InDesign SDK**
   - Download from Adobe Developer Portal
   - Extract to `C:\Adobe\InDesign SDK` (Windows) or `/Applications/Adobe InDesign SDK` (macOS)

2. **Install Dependencies**
   - RapidJSON (included in project)
   - CMake 3.20+

### Building the Plugin

#### Windows
```bash
mkdir build
cd build
cmake .. -G "Visual Studio 16 2019" -A x64
cmake --build . --config Release
```

#### macOS
```bash
mkdir build
cd build
cmake .. -G Xcode
cmake --build . --config Release
```

### Installing the Plugin

1. Copy the generated `.inx` file to your InDesign plugins folder:
   - **Windows**: `C:\Program Files\Adobe\Adobe InDesign 2023\Plug-Ins\`
   - **macOS**: `/Applications/Adobe InDesign 2023/Plug-Ins/`

2. Restart InDesign
3. The plugin will appear in the Window menu

## 📖 Usage

### Basic Workflow

1. **Open InDesign AutoStyler Panel**
   - Go to `Window > InDesign AutoStyler`

2. **Load a Template**
   - Click "Load Template" and select a JSON template file
   - Or use the default template provided

3. **Import Content**
   - Click "Import Content" and select your source file
   - Supported formats: TXT, DOCX, PDF

4. **Apply Styles**
   - Click "Apply Styles" to automatically format the content
   - Use "Preview" to see changes before applying

5. **Export Document**
   - Export as PDF or save as packaged InDesign file

### Template Configuration

Templates are JSON files that define styling rules. Here's an example:

```json
{
  "name": "Corporate Document",
  "styles": {
    "heading1": {
      "font": "Arial Bold",
      "size": 24,
      "color": "#2C3E50",
      "spacing": { "before": 18, "after": 12 }
    },
    "paragraph": {
      "font": "Arial",
      "size": 12,
      "color": "#34495E",
      "alignment": "justify",
      "spacing": { "before": 0, "after": 6 }
    }
  }
}
```

## 🏗️ Project Structure

```
InDesignAutoStyler/
├── CMakeLists.txt              # Build configuration
├── README.md                   # This file
├── docs/                       # Documentation
│   ├── installation_guide.md
│   ├── usage_guide.md
│   └── sdk_setup.md
├── src/                        # Source code
│   ├── main.cpp
│   ├── DocumentManager.cpp
│   ├── StyleManager.cpp
│   ├── TemplateParser.cpp
│   ├── PluginUI.cpp
│   └── utils/
│       ├── Logger.cpp
│       └── ErrorHandler.cpp
├── include/                    # Header files
│   ├── DocumentManager.h
│   ├── StyleManager.h
│   ├── TemplateParser.h
│   ├── PluginUI.h
│   ├── Logger.h
│   └── ErrorHandler.h
├── templates/                  # Style templates
│   └── default_template.json
├── tests/                      # Unit tests
│   ├── test_style_manager.cpp
│   ├── test_template_parser.cpp
│   └── test_document_manager.cpp
└── assets/                     # Plugin assets
    └── icons/
        ├── plugin_icon.png
        └── preview_icon.png
```

## 🧪 Testing

Run the unit tests:

```bash
cd build
ctest --verbose
```

## 📚 API Reference

### Core Classes

- **DocumentManager**: Handles file import/export operations
- **StyleManager**: Applies styles and manages style definitions
- **TemplateParser**: Reads and parses JSON template files
- **PluginUI**: Manages the InDesign plugin interface

### Key Methods

```cpp
// DocumentManager
bool importDocument(const std::string& filePath);
bool exportToPDF(const std::string& outputPath);
bool saveAsInDesign(const std::string& outputPath);

// StyleManager
bool applyStyles(const StyleTemplate& template);
bool createStyle(const std::string& name, const StyleDefinition& definition);

// TemplateParser
StyleTemplate loadTemplate(const std::string& filePath);
bool saveTemplate(const StyleTemplate& template, const std::string& filePath);
```

## 🤝 Contributing

1. Fork the repository
2. Create a feature branch
3. Make your changes
4. Add tests for new functionality
5. Submit a pull request

## 📄 License

This project is licensed under the MIT License - see the LICENSE file for details.

## 🆘 Support

- Check the [documentation](docs/) for detailed guides
- Open an issue for bug reports
- Contact the development team for feature requests

## 🔄 Version History

- **v1.0.0** - Initial release with core functionality
  - Basic style application
  - JSON template support
  - Cross-platform compatibility
  - PDF and INDD export

---

**Note**: This plugin requires Adobe InDesign SDK for compilation. Please ensure you have the SDK installed before building.
