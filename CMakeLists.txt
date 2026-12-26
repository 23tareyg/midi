cmake_minimum_required(VERSION 3.16)

project(PianoProject LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Include RtMidi
add_subdirectory(lib/rtmidi)

include(FetchContent)
FetchContent_Declare(SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 3.1.0
    GIT_SHALLOW ON
    EXCLUDE_FROM_ALL
    SYSTEM)
FetchContent_MakeAvailable(SFML)

# Create executables
add_executable(midi-project
    src/main.cpp
)
target_compile_options(midi-project PRIVATE -fexperimental-library)
target_link_options(midi-project PRIVATE -fexperimental-library)
target_include_directories(midi-project PRIVATE include)

add_executable(sfml
    src/sfml.cpp
)
target_compile_options(sfml PRIVATE -fexperimental-library)
target_link_options(sfml PRIVATE -fexperimental-library)
target_include_directories(sfml PRIVATE include)

# Link libraries
target_link_libraries(sfml PRIVATE SFML::Graphics rtmidi)
target_link_libraries(midi-project PRIVATE rtmidi)
