## Installation Guide

### Prerequisites
- Adobe InDesign 2023+
- Adobe InDesign SDK (matching your InDesign version)
- CMake 3.20+
- Windows: Visual Studio 2019+
- macOS: Xcode 12+

### Steps
1. Install the Adobe InDesign SDK and note its path.
2. Clone or copy the project to your machine.
3. Open a terminal in the project root.

#### Windows
```
mkdir build && cd build
cmake .. -G "Visual Studio 16 2019" -A x64 -DINDESIGN_SDK_PATH="C:/Adobe/InDesign SDK"
cmake --build . --config Release
```

#### macOS
```
mkdir build && cd build
cmake .. -G Xcode -DINDESIGN_SDK_PATH="/Applications/Adobe InDesign SDK"
cmake --build . --config Release
```

### Installing the Plugin
- Copy the produced plugin bundle/file to the InDesign Plug-Ins folder:
  - Windows: `C:\Program Files\Adobe\Adobe InDesign 2023\Plug-Ins\`
  - macOS: `/Applications/Adobe InDesign 2023/Plug-Ins/`

Restart InDesign and open Window > InDesign AutoStyler to use the panel.
