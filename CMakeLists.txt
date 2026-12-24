cmake_minimum_required(VERSION 3.16)

project(PianoProject LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Include RtMidi
add_subdirectory(lib/rtmidi)

# Create executable
add_executable(midi-project
    src/main.cpp
)
target_compile_options(midi-project PRIVATE -fexperimental-library)
target_link_options(midi-project PRIVATE -fexperimental-library)
target_include_directories(midi-project PRIVATE include)

# Link RtMidi
target_link_libraries(midi-project PRIVATE rtmidi)
