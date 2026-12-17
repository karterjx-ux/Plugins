cmake_minimum_required(VERSION 3.22)
project(PluginSuite VERSION 0.1.0)
set(CMAKE_CXX_STANDARD 17)

include(FetchContent)
FetchContent_Declare(JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 8.0.4
    GIT_SHALLOW TRUE)
FetchContent_MakeAvailable(JUCE)

# Each plugin lives in its own folder and is built as a separate VST3.
add_subdirectory(BusGlue)
add_subdirectory(Compressor)
add_subdirectory(EQ)
add_subdirectory(Reverb)
add_subdirectory(Delay)
add_subdirectory(Saturation)
