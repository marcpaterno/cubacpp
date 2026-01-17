# Setup Instructions for cubacpp Development

## 🎉 No Manual Installation Required!

The project now uses CMake's FetchContent to **automatically download and build** both CUBA and GSL libraries during the first build. You don't need to install anything manually!

## Quick Start (Recommended)

Just build the project - dependencies will be downloaded automatically:

1. **Configure and Build** (first time may take a few minutes):
   ```bash
   # Press Cmd+Shift+B in VS Code
   # Or run:
   cmake -B build -S . -DCMAKE_BUILD_TYPE=Debug -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
   cmake --build build
   ```

2. **Done!** CUBA 4.2 and GSL 2.8 will be automatically downloaded, built, and linked.

## Alternative: Use System Libraries

If you prefer to use system-installed libraries (e.g., via Homebrew):

### 1. Install CUBA Library

#### Option A: Install via Homebrew (macOS)
```bash
brew install cuba
```

#### Option B: Manual Installation
1. Download CUBA from http://www.feynarts.de/cuba
2. Extract and build:
   ```bash
   cd cuba-*
   ./configure --prefix=$HOME
   make
   make install
   ```

#### Option C: Use the provided script
```bash
cd scripts
./build_sharedlib.sh
```
This will download and build CUBA as a shared library.

### 2. Install GSL (GNU Scientific Library)

#### macOS (Homebrew)
```bash
brew install gsl
```

#### Ubuntu/Debian
```bash
sudo apt-get install libgsl-dev
```

#### Fedora/RHEL
```bash
sudo dnf install gsl-devel
```

### 3. Configure CMake to Use System Libraries

Run the task "CMake: Configure (Use System Libraries)" or:
```bash
cmake -B build -S . -DUSE_FETCHCONTENT=OFF -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
```

### 3. Install Recommended VS Code Extensions

Open VS Code and install:
- C/C++ Extension Pack (ms-vscode.cpptools-extension-pack)
- CMake Tools (ms-vscode.cmake-tools)
- CMake Language Support (twxs.cmake)

Or let VS Code prompt you to install them automatically.

## Building the Project

### Using Automatic Dependencies (Default - Recommended)

Just build! Dependencies will be fetched automatically on first build:

1. **Build the project**
   ```
   Press: Cmd+Shift+B
   ```
   
   The first build will:
   - Download CUBA 4.2 (~300KB)
   - Download GSL 2.8 (~5MB)
   - Build both libraries (takes 2-5 minutes first time)
   - Build cubacpp and all tests
   - Generate `compile_commands.json` for IntelliSense

2. **Run tests**
   ```
   Press: Cmd+Shift+P → "Tasks: Run Test Task" → "Test: Run All Tests"
   ```

### Using System Libraries

If you've installed CUBA and GSL manually:

1. **Configure with system libraries**
   ```
   Press: Cmd+Shift+P → "Tasks: Run Task" → "CMake: Configure (Use System Libraries)"
   ```

2. **Build**
   ```
   Press: Cmd+Shift+B
   ```

## Troubleshooting

### Error: "Could NOT find CUBA"
- Install CUBA (see above)
- If installed in custom location: Use "CMake: Configure with Custom Paths" task
- Set CUBA_DIR environment variable: `export CUBA_DIR=/path/to/cuba`

### Error: "Could NOT find GSL"
- Install GSL (see above)
- If installed in custom location, add to CMake configuration:
  `cmake -B build -S . -DGSL_DIR=/path/to/gsl`

### IntelliSense not working
1. Ensure CMake configuration completed successfully
2. Check that `build/compile_commands.json` exists
3. Reload VS Code: `Cmd+Shift+P` → "Developer: Reload Window"

## Current Status

- ✅ CMake configured to auto-download dependencies
- ✅ CUBA 4.2 will be fetched automatically on first build
- ✅ GSL 2.8 will be fetched automatically on first build
- ✅ VS Code configuration files created
- ✅ No manual installation required!

## Next Steps

1. **Just build**: Press `Cmd+Shift+B`
2. **Wait for first-time dependency build** (2-5 minutes)
3. **Start coding with full IntelliSense support!**

Subsequent builds will be fast since dependencies are already built.
