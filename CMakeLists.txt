cmake_minimum_required(VERSION 3.22)

project(PsyNotes VERSION 1.1.0)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Match WebView2LoaderStatic.lib runtime library on Windows (/MT in Release, /MTd in Debug)
if(MSVC)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif()

include(FetchContent)
FetchContent_Declare(
    JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 8.0.15
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(JUCE)

if(WIN32)
    set(PSYNOTES_NEEDS_WEBVIEW2 TRUE)
else()
    set(PSYNOTES_NEEDS_WEBVIEW2 FALSE)
endif()

juce_add_plugin(PsyNotes
    COMPANY_NAME "PsyNotes"
    BUNDLE_ID "com.psynotes.vst3"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS TRUE
    COPY_PLUGIN_AFTER_BUILD FALSE
    PLUGIN_MANUFACTURER_CODE Psyn
    PLUGIN_CODE Pnot
    FORMATS VST3
    PRODUCT_NAME "PsyNotes"
    NEEDS_WEB_BROWSER TRUE
    NEEDS_WEBVIEW2 ${PSYNOTES_NEEDS_WEBVIEW2}
)

juce_add_binary_data(PsyNotesAssets
    SOURCES
        web/index.html
)

set_target_properties(PsyNotesAssets PROPERTIES
    POSITION_INDEPENDENT_CODE TRUE
)

target_sources(PsyNotes
    PRIVATE
        Source/PluginProcessor.h
        Source/PluginProcessor.cpp
        Source/PluginEditor.h
        Source/PluginEditor.cpp
)

target_compile_definitions(PsyNotes
    PUBLIC
        JUCE_WEB_BROWSER=1
        JUCE_USE_CURL=0
        JUCE_VST3_CAN_REPLACE_VST2=0
        $<$<PLATFORM_ID:Windows>:JUCE_USE_WIN_WEBVIEW2_WITH_STATIC_LINKING=1>
)

target_link_libraries(PsyNotes
    PRIVATE
        PsyNotesAssets
        juce::juce_audio_utils
        juce::juce_gui_extra
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_warning_flags
)
