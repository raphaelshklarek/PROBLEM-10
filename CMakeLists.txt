# PROBLEM 10 — the plugin (VST3, AU on the Mac, LV2 on Linux) and the standalone app, with JUCE 8.
#   cmake -B build -DCMAKE_BUILD_TYPE=Release && cmake --build build --config Release
# JUCE comes from GitHub (or -DPROBLEM10_JUCE_DIR=/path/to/JUCE).
cmake_minimum_required(VERSION 3.22)

if(APPLE)
    set(CMAKE_OSX_DEPLOYMENT_TARGET "10.13" CACHE STRING "")
    if(NOT CMAKE_OSX_ARCHITECTURES)
        set(CMAKE_OSX_ARCHITECTURES "arm64;x86_64" CACHE STRING "" FORCE)
    endif()
endif()
# Windows: the MSVC runtime built in (no MSVCP140.dll needed)
if(WIN32)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif()

# the version: the release's own number (VERSION), also the one the DAW shows
file(STRINGS "${CMAKE_CURRENT_SOURCE_DIR}/VERSION" PLUGIN_VERSION LIMIT_COUNT 1)
string(STRIP "${PLUGIN_VERSION}" PLUGIN_VERSION)
project(PROBLEM10 VERSION ${PLUGIN_VERSION} LANGUAGES C CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(PROBLEM10_JUCE_DIR "" CACHE PATH "a JUCE checkout (empty: from GitHub)")
if(PROBLEM10_JUCE_DIR)
    add_subdirectory(${PROBLEM10_JUCE_DIR} juce)
else()
    include(FetchContent)
    FetchContent_Declare(juce
        GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
        GIT_TAG 8.0.15
        GIT_SHALLOW TRUE)
    FetchContent_MakeAvailable(juce)
endif()

set(PROBLEM10_FORMATS VST3 Standalone)
if(PROBLEM10_LOCAL_TEST)
    set(PROBLEM10_FORMATS VST3)
endif()
if(APPLE)
    list(APPEND PROBLEM10_FORMATS AU)
endif()
if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    list(APPEND PROBLEM10_FORMATS LV2)
endif()

juce_add_plugin(Problem10
    ICON_BIG "${CMAKE_CURRENT_SOURCE_DIR}/res/icon.png"    # the app icon (tools/icon/make_icon.py in swtd-common)
    PRODUCT_NAME "PROBLEM 10"
    COMPANY_NAME "swtdr34mz"
    BUNDLE_ID "com.swtdr34mz.problem10"
    LV2URI "https://github.com/swtdr34mz-afk/PROBLEM-10"
    PLUGIN_MANUFACTURER_CODE Swtd
    PLUGIN_CODE Pb10
    FORMATS ${PROBLEM10_FORMATS}
    IS_SYNTH TRUE
    NEEDS_MIDI_INPUT TRUE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD FALSE
    VST3_CATEGORIES Instrument Synth
    AU_MAIN_TYPE kAudioUnitType_MusicDevice
    MICROPHONE_PERMISSION_ENABLED FALSE
    BLUETOOTH_PERMISSION_ENABLED TRUE
    BLUETOOTH_PERMISSION_TEXT "PROBLEM 10 uses Bluetooth to connect Bluetooth MIDI keyboards and controllers.")

juce_add_binary_data(Problem10Data SOURCES
    fonts/FiraSans-SemiBold.ttf
    fonts/FiraSans-Bold.ttf
    fonts/FiraSans-ExtraBold.ttf
    fonts/AnonymousPro-Bold.ttf
    fonts/FugazOne-Regular.ttf
    res/swtdr34mz-tag.png
    res/knob-p10.png)

set(P10_SOURCES src/PluginProcessor.cpp src/PluginEditor.cpp src/ui/Look.cpp src/ui/Render.cpp dsp/Engine.cpp dsp/Params.cpp dsp/Presets.cpp)
target_sources(Problem10 PRIVATE ${P10_SOURCES})
target_include_directories(Problem10 PRIVATE dsp src common)
target_compile_definitions(Problem10 PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
    JUCE_DISPLAY_SPLASH_SCREEN=0)
target_link_libraries(Problem10 PRIVATE
    Problem10Data
    juce::juce_audio_utils
    PUBLIC
    juce::juce_recommended_config_flags
    juce::juce_recommended_lto_flags
    juce::juce_recommended_warning_flags)

# the engine's tests (no JUCE): ctest, or build/problem10_engine_tests
enable_testing()
add_executable(problem10_engine_tests tests/engine_tests.cpp dsp/Engine.cpp dsp/Params.cpp dsp/Presets.cpp)
target_include_directories(problem10_engine_tests PRIVATE dsp)
add_test(NAME engine COMMAND problem10_engine_tests)

# the editor's picture without a window (tools/snapshot.cpp): -DPROBLEM10_SNAPSHOT=ON
option(PROBLEM10_PTEST "build the program tests" OFF)
if(PROBLEM10_PTEST)
    juce_add_console_app(Problem10ProgramTests PRODUCT_NAME "Problem10ProgramTests")
    target_sources(Problem10ProgramTests PRIVATE tests/program_tests.cpp ${P10_SOURCES})
    target_include_directories(Problem10ProgramTests PRIVATE dsp src common)
    target_compile_definitions(Problem10ProgramTests PRIVATE JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 JUCE_STANDALONE_APPLICATION=1
        JucePlugin_Build_Standalone=0)
    target_link_libraries(Problem10ProgramTests PRIVATE Problem10Data juce::juce_audio_utils juce::juce_recommended_config_flags)
endif()
option(PROBLEM10_SNAPSHOT "build Problem10Shot" OFF)
if(PROBLEM10_SNAPSHOT)
    juce_add_console_app(Problem10Shot PRODUCT_NAME "Problem10Shot")
    target_sources(Problem10Shot PRIVATE tools/snapshot.cpp ${P10_SOURCES})
    target_include_directories(Problem10Shot PRIVATE dsp src common)
    target_compile_definitions(Problem10Shot PRIVATE JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 JUCE_STANDALONE_APPLICATION=1
        JucePlugin_Build_Standalone=0)
    target_link_libraries(Problem10Shot PRIVATE Problem10Data juce::juce_audio_utils juce::juce_recommended_config_flags)
endif()
