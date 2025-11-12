# Payroll Management System GUI

This is a simple, cross-platform payroll management application with a graphical user interface, built with C++ and the Dear ImGui library.

## Prerequisites

1.  **A C++ Compiler**:
    *   **Windows**: Visual Studio with the "Desktop development with C++" workload.
    *   **macOS**: Xcode Command Line Tools (`xcode-select --install`).
    *   **Linux**: `build-essential` (or equivalent for your distribution, e.g., `sudo apt-get install build-essential`).

2.  **CMake**:
    *   Must be installed and available in your system's PATH.
    *   You can download it from [cmake.org](https://cmake.org/download/).

3.  **Git**:
    *   Required by CMake to download dependencies.

## How to Build and Run

All dependencies (ImGui, GLFW) are downloaded automatically by CMake.

### 1. Configure with CMake

Open your terminal or command prompt, navigate into the `payroll-gui` directory, and run the following commands:

```bash
# Create a build directory
cmake -B build

# On macOS, you may need to specify the generator for modern OpenGL
# cmake -B build -G "Xcode"
```

### 2. Build the Project

After configuration is successful, build the project using CMake:

```bash
# This command invokes the native build system (e.g., Make, MSBuild, Ninja)
cmake --build build
```

### 3. Run the Application

The executable will be located in the `build` directory (or a subdirectory like `build/Debug`).

```bash
# On Linux or macOS
./build/PayrollGUI

# On Windows
.\build\Debug\PayrollGUI.exe
```
