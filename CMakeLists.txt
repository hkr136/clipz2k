# ★·.·´¯`·.·★ CLIPZ2K CMake Configuration ★·.·´¯`·.·★
cmake_minimum_required(VERSION 3.22)

project(CLIPZ2K VERSION 1.0.0)

# C++ Standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# JUCE path - adjust this to your JUCE installation
# Option 1: Set JUCE_DIR environment variable
# Option 2: Uncomment and set path below
# set(JUCE_DIR "/path/to/JUCE")

# Find JUCE
if(DEFINED ENV{JUCE_DIR})
    set(JUCE_DIR $ENV{JUCE_DIR})
endif()

if(NOT DEFINED JUCE_DIR)
    # Try common locations
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/../JUCE")
        set(JUCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../JUCE")
    elseif(EXISTS "/usr/local/JUCE")
        set(JUCE_DIR "/usr/local/JUCE")
    elseif(EXISTS "C:/JUCE")
        set(JUCE_DIR "C:/JUCE")
    else()
        message(FATAL_ERROR "JUCE not found! Please set JUCE_DIR or the JUCE_DIR environment variable.")
    endif()
endif()

message(STATUS "Using JUCE from: ${JUCE_DIR}")
add_subdirectory(${JUCE_DIR} ${CMAKE_BINARY_DIR}/JUCE)

# Plugin sources
set(PLUGIN_SOURCES
    Source/PluginProcessor.cpp
    Source/PluginProcessor.h
    Source/PluginEditor.cpp
    Source/PluginEditor.h
    Source/DSP/Clipper.h
    Source/DSP/ClipperModes.h
    Source/Utils/Constants.h
)

# Create the plugin
juce_add_plugin(CLIPZ2K
    COMPANY_NAME "CLIPZ2K"
    PLUGIN_MANUFACTURER_CODE Clpz
    PLUGIN_CODE Cl2k
    FORMATS VST3 AU Standalone
    PRODUCT_NAME "CLIPZ2K"
    
    # Plugin characteristics
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    
    # Version
    PLUGIN_VERSION 1.0.0
    
    # Bundle ID for macOS
    BUNDLE_ID "com.clipz2k.clipz2k"
    
    # Icon (optional)
    # ICON_BIG ""
    # ICON_SMALL ""
)

# Add sources
target_sources(CLIPZ2K PRIVATE ${PLUGIN_SOURCES})

# Include directories
target_include_directories(CLIPZ2K PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/Source
)

# Compile definitions
target_compile_definitions(CLIPZ2K PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
    JUCE_DISPLAY_SPLASH_SCREEN=0
    
    # Plugin info
    JucePlugin_Name="CLIPZ2K"
    JucePlugin_Desc="Modern clipper with Y2K aesthetics"
    JucePlugin_Manufacturer="CLIPZ2K"
    JucePlugin_ManufacturerWebsite="https://github.com/clipz2k"
    JucePlugin_ManufacturerEmail=""
    JucePlugin_ManufacturerCode=0x436c707a  # "Clpz"
    JucePlugin_PluginCode=0x436c326b        # "Cl2k"
    JucePlugin_IsSynth=0
    JucePlugin_WantsMidiInput=0
    JucePlugin_ProducesMidiOutput=0
    JucePlugin_IsMidiEffect=0
    JucePlugin_EditorRequiresKeyboardFocus=0
    JucePlugin_Version=1.0.0
    JucePlugin_VersionCode=0x10000
    JucePlugin_VersionString="1.0.0"
)

# Link JUCE modules
target_link_libraries(CLIPZ2K
    PRIVATE
        juce::juce_audio_basics
        juce::juce_audio_devices
        juce::juce_audio_formats
        juce::juce_audio_plugin_client
        juce::juce_audio_processors
        juce::juce_audio_utils
        juce::juce_core
        juce::juce_data_structures
        juce::juce_dsp
        juce::juce_events
        juce::juce_graphics
        juce::juce_gui_basics
        juce::juce_gui_extra
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags
)

# Platform-specific settings
if(APPLE)
    # macOS / iOS specific
    set_target_properties(CLIPZ2K PROPERTIES
        XCODE_ATTRIBUTE_CLANG_ENABLE_OBJC_ARC YES
    )
elseif(WIN32)
    # Windows specific
    target_compile_definitions(CLIPZ2K PRIVATE
        _USE_MATH_DEFINES
    )
endif()

# Output message
message(STATUS "")
message(STATUS "★·.·´¯`·.·★ CLIPZ2K Build Configuration ★·.·´¯`·.·★")
message(STATUS "  Version: ${PROJECT_VERSION}")
message(STATUS "  Formats: VST3, AU, Standalone")
message(STATUS "  JUCE: ${JUCE_DIR}")
message(STATUS "")
