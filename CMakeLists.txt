cmake_minimum_required(VERSION 3.20)
project(InDesignAutoStyler VERSION 1.0.0 LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Platform detection
if(WIN32)
    set(PLATFORM_WINDOWS TRUE)
    message(STATUS "Building for Windows")
elseif(APPLE)
    set(PLATFORM_MACOS TRUE)
    message(STATUS "Building for macOS")
else()
    message(FATAL_ERROR "Unsupported platform")
endif()

# Include directories
include_directories(include)
include_directories(src)

# Find required packages
find_package(PkgConfig REQUIRED)

# RapidJSON for JSON parsing
find_path(RAPIDJSON_INCLUDE_DIRS 
    NAMES rapidjson/rapidjson.h
    PATHS 
        /usr/include
        /usr/local/include
        /opt/homebrew/include
        "C:/vcpkg/installed/x64-windows/include"
)

if(NOT RAPIDJSON_INCLUDE_DIRS)
    message(FATAL_ERROR "RapidJSON not found. Please install RapidJSON or set RAPIDJSON_INCLUDE_DIRS")
endif()

# Adobe InDesign SDK paths
if(PLATFORM_WINDOWS)
    set(INDESIGN_SDK_PATH "C:/Adobe/InDesign SDK")
    set(INDESIGN_SDK_INCLUDE "${INDESIGN_SDK_PATH}/public/sdk")
    set(INDESIGN_SDK_LIB "${INDESIGN_SDK_PATH}/public/sdk/lib")
elseif(PLATFORM_MACOS)
    set(INDESIGN_SDK_PATH "/Applications/Adobe InDesign SDK")
    set(INDESIGN_SDK_INCLUDE "${INDESIGN_SDK_PATH}/public/sdk")
    set(INDESIGN_SDK_LIB "${INDESIGN_SDK_PATH}/public/sdk/lib")
endif()

# Check if InDesign SDK exists
if(NOT EXISTS ${INDESIGN_SDK_INCLUDE})
    message(WARNING "Adobe InDesign SDK not found at ${INDESIGN_SDK_INCLUDE}")
    message(STATUS "Please install Adobe InDesign SDK and set INDESIGN_SDK_PATH")
endif()

include_directories(${INDESIGN_SDK_INCLUDE})
include_directories(${RAPIDJSON_INCLUDE_DIRS})

# Source files
set(SOURCES
    src/main.cpp
    src/DocumentManager.cpp
    src/StyleManager.cpp
    src/TemplateParser.cpp
    src/PluginUI.cpp
    src/utils/Logger.cpp
    src/utils/ErrorHandler.cpp
)

# Header files
set(HEADERS
    include/DocumentManager.h
    include/StyleManager.h
    include/TemplateParser.h
    include/PluginUI.h
    include/Logger.h
    include/ErrorHandler.h
)

# Create the plugin library
add_library(InDesignAutoStyler SHARED ${SOURCES} ${HEADERS})

# Platform-specific linking
if(PLATFORM_WINDOWS)
    target_link_libraries(InDesignAutoStyler
        "${INDESIGN_SDK_LIB}/Win64/IDLib.lib"
        "${INDESIGN_SDK_LIB}/Win64/IDLibDebug.lib"
        "${INDESIGN_SDK_LIB}/Win64/IDLibRelease.lib"
    )
    set_target_properties(InDesignAutoStyler PROPERTIES
        SUFFIX ".inx"
        OUTPUT_NAME "InDesignAutoStyler"
    )
elseif(PLATFORM_MACOS)
    target_link_libraries(InDesignAutoStyler
        "${INDESIGN_SDK_LIB}/Mac/IDLib.a"
    )
    set_target_properties(InDesignAutoStyler PROPERTIES
        BUNDLE TRUE
        BUNDLE_EXTENSION "inx"
        OUTPUT_NAME "InDesignAutoStyler"
    )
endif()

# Compiler-specific options
if(MSVC)
    target_compile_options(InDesignAutoStyler PRIVATE /W4)
    target_compile_definitions(InDesignAutoStyler PRIVATE
        WIN32_LEAN_AND_MEAN
        NOMINMAX
        _CRT_SECURE_NO_WARNINGS
    )
else()
    target_compile_options(InDesignAutoStyler PRIVATE -Wall -Wextra -Wpedantic)
endif()

# Include directories for the target
target_include_directories(InDesignAutoStyler PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${INDESIGN_SDK_INCLUDE}
    ${RAPIDJSON_INCLUDE_DIRS}
)

# Unit tests
enable_testing()
add_subdirectory(tests)

# Installation
install(TARGETS InDesignAutoStyler
    RUNTIME DESTINATION bin
    LIBRARY DESTINATION lib
    ARCHIVE DESTINATION lib
)

# Install templates and assets
install(DIRECTORY templates/ DESTINATION share/InDesignAutoStyler/templates)
install(DIRECTORY assets/ DESTINATION share/InDesignAutoStyler/assets)
