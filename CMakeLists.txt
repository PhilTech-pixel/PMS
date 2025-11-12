# Minimum required version of CMake
cmake_minimum_required(VERSION 3.15)

# Project name and language
project(PayrollGUI LANGUAGES CXX)

# Set C++ standard to C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# --- Qt Setup ---
# Find Qt5 and the required Widgets component
find_package(Qt5 COMPONENTS Widgets REQUIRED)

# Enable AUTOMOC for handling Qt's meta-object compilation (for signals/slots)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)


# --- Fetch Dependencies ---
# We use FetchContent to automatically download libraries at configure time.
include(FetchContent)

# Fetch LibHaru for PDF generation
FetchContent_Declare(
  libharu
  GIT_REPOSITORY https://github.com/libharu/libharu.git
  GIT_TAG        master # Or a specific release tag
)
FetchContent_MakeAvailable(libharu)

# --- Source Files ---
# List all the .cpp files for our application
set(SOURCES
    src/main.cpp
    src/employee.cpp
    src/payroll_system.cpp
    src/mainwindow.cpp
    src/resources.qrc
)

# --- Executable ---
# Create the executable from our source files
add_executable(PayrollGUI ${SOURCES})

# --- Include Directories ---
# Tell the compiler where to find header files
target_include_directories(PayrollGUI PRIVATE
    src
    ${libharu_SOURCE_DIR}/include
    ${libharu_BINARY_DIR}/include
)

# --- Linking ---
# Link our executable against the libraries it needs
target_link_libraries(PayrollGUI PRIVATE
    Qt5::Widgets
    hpdf
)

# --- Output Location ---
# Optional: place the final executable in a more predictable location
set_target_properties(PayrollGUI PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}"
)
