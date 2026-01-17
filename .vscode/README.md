# VS Code Configuration for cubacpp

This directory contains VS Code configuration files for the cubacpp project.

## 🎉 Auto-Download Dependencies

**No manual installation required!** The project now automatically downloads and builds CUBA and GSL libraries.

Current status:
- ✅ **CUBA 4.2** - Will be auto-downloaded on first build
- ✅ **GSL 2.8** - Will be auto-downloaded on first build
- ✅ VS Code configuration ready

### Quick Start

Just press **`Cmd+Shift+B`** to build!

First build takes 2-5 minutes (downloading and building dependencies).  
Subsequent builds are fast.

📖 See **[SETUP.md](SETUP.md)** for details and alternative configurations.

---

## Files Overview

### `c_cpp_properties.json`
Configures C++ IntelliSense for code navigation and completion:
- C++17 standard support
- Include paths for cubacpp headers and external dependencies
- Integration with CMake's `compile_commands.json`
- Support for CUBA and GSL library paths (Homebrew and standard locations)

### `settings.json`
Workspace-specific settings:
- File associations for `.hh` and `.cc` files
- C++ standard configuration
- CMake settings with automatic compile commands generation
- Test adapter configuration for Catch2

### `tasks.json`
Build and test tasks accessible via `Cmd+Shift+P` → "Tasks: Run Task":

#### Build Tasks
- **CMake: Configure** - Configure with custom compiler selection
- **CMake: Configure (Auto)** - Auto-detect compiler
- **CMake: Build All** ⭐ (Default: `Cmd+Shift+B`) - Build all targets
- **CMake: Build Tests Only** - Build only test executables
- **CMake: Build Performance Tools** - Build performance comparison tools
- **CMake: Clean Build Directory** - Remove entire build directory
- **CMake: Clean Build Artifacts** - Clean but keep CMake cache

#### Test Tasks
- **Test: Run All Tests** ⭐ (Default test task) - Run all tests with CTest
- **Test: Run Specific Test** - Select and run a specific test
- **Test: Run integration_volume_test** - Direct execution
- **Test: Run integrand_traits_test** - Direct execution
- **Test: Run integrand_test** - Direct execution
- **Test: Run integration_test** - Direct execution

#### Performance Tasks
- **Performance: Run performance_comparison** - Run performance test 1
- **Performance: Run performance_comparison2** - Run performance test 2
- **Performance: Run performance_comparison3** - Run performance test 3

#### Utility Tasks
- **Utility: Run two_d_plot** - Run 2D plotting utility
- **Build and Test: Full Pipeline** - Complete build and test sequence

### `launch.json`
Debug configurations for LLDB debugger:
- Debug configurations for all test executables
- Debug configurations for performance tools
- Pre-launch tasks automatically build required targets

### `extensions.json`
Recommended VS Code extensions:
- C/C++ Extension Pack (IntelliSense, debugging)
- CMake Tools (CMake integration)
- CMake language support (syntax highlighting)
- Catch2 Test Adapter (test discovery and running)

## Getting Started

1. **Install Recommended Extensions**
   - VS Code will prompt you automatically
   - Or manually: `Cmd+Shift+P` → "Extensions: Show Recommended Extensions"

2. **Configure and Build**
   - Press `Cmd+Shift+B` to build (will configure if needed)
   - Or run "CMake: Configure (Auto)" task first

3. **Enable IntelliSense**
   - After first build, `compile_commands.json` will be generated
   - IntelliSense will automatically use it for accurate code completion

4. **Run Tests**
   - `Cmd+Shift+P` → "Tasks: Run Test Task" → "Test: Run All Tests"
   - Or run individual test tasks

5. **Debug**
   - Set breakpoints in code
   - Press `F5` or use Run & Debug panel
   - Select appropriate debug configuration

## Build System Details

The project uses CMake with the following targets:

### Test Targets
- `integration_volume_test` - Tests for integration volume handling
- `integrand_traits_test` - Tests for integrand traits
- `integrand_test` - Tests for integrand functionality
- `integration_test` - Main integration tests

### Utility Targets
- `two_d_plot` - 2D plotting utility
- `performance_comparison` - Performance benchmark 1
- `performance_comparison2` - Performance benchmark 2
- `performance_comparison3` - Performance benchmark 3

### Dependencies
- **CUBA** - Multidimensional integration library
  - Can be installed via Homebrew: `brew install cuba`
  - Or manually from http://www.feynarts.de/cuba
- **GSL** - GNU Scientific Library
  - Can be installed via Homebrew: `brew install gsl`
  - Or via apt: `sudo apt-get install libgsl-dev`

## Keyboard Shortcuts

- `Cmd+Shift+B` - Run default build task
- `F5` - Start debugging
- `Cmd+Shift+P` - Command palette (access all tasks)
- `Cmd+Shift+T` - Run test task

## Troubleshooting

### IntelliSense not working
1. Ensure `compile_commands.json` exists in `build/` directory
2. Run "CMake: Configure (Auto)" task to generate it
3. Reload VS Code window: `Cmd+Shift+P` → "Developer: Reload Window"

### CUBA or GSL not found
1. Install dependencies (see Dependencies section above)
2. If installed in custom location, update CMake configuration:
   - Modify "CMake: Configure" task arguments
   - Add: `-DCUBA_DIR=/path/to/cuba` or `-DGSL_DIR=/path/to/gsl`

### Build errors
1. Check compiler version supports C++17
2. Ensure all dependencies are installed
3. Try clean rebuild: "CMake: Clean Build Directory" then build again

## Custom Compiler

To use a specific compiler (e.g., GCC 7+):
1. Run "CMake: Configure" task (not Auto)
2. Enter compiler path when prompted (e.g., `/usr/local/bin/g++-7`)
3. Or set in command line: `cmake -DCMAKE_CXX_COMPILER=g++-7 ...`
