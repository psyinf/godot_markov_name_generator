# Quick Build Guide

## Prerequisites

1. **CMake 3.21+**
   ```powershell
   # Check version
   cmake --version
   ```

2. **C++ Compiler**
   - Windows: Visual Studio 2019+ or Visual Studio Build Tools
   - Linux: GCC 9+ or Clang
   - macOS: Xcode Command Line Tools

3. **Git** (for submodules)

## Initial Setup

```powershell
# Clone repository with submodules
git clone --recursive https://github.com/yourusername/MarkovNameGen.git
cd MarkovNameGen

# Or if already cloned, initialize submodules
git submodule update --init --recursive
```

## Build Commands (Using CMake Presets)

### Windows

```powershell
# Debug
cmake --preset windows-debug
cmake --build --preset windows-debug

# Release
cmake --preset windows-release
cmake --build --preset windows-release
```

### Linux

```bash
# Debug
cmake --preset linux-debug
cmake --build --preset linux-debug

# Release
cmake --preset linux-release
cmake --build --preset linux-release
```

### macOS

```bash
# Debug (Universal Binary: x86_64 + arm64)
cmake --preset macos-debug
cmake --build --preset macos-debug

# Release (Universal Binary)
cmake --preset macos-release
cmake --build --preset macos-release
```

## Testing in Godot

After building, open the demo project:

1. Open Godot 4.5+
2. Import/Open the `demo/project.godot` file
3. The extension should load automatically
4. Check Output tab for any errors

The built libraries are placed in:
```
demo/addons/markov_names/bin/
├── libmarkov_names.windows.template_debug.x86_64.dll
├── libmarkov_names.windows.template_release.x86_64.dll
├── libmarkov_names.linux.template_debug.x86_64.so
├── libmarkov_names.linux.template_release.x86_64.so
├── libmarkov_names.macos.template_debug.universal.framework/
└── libmarkov_names.macos.template_release.universal.framework/
```

## Legacy Build (SCons)

**Note:** SCons is no longer supported with godot-cpp 4.5+. Use CMake instead.

## Troubleshooting
scons platform=macos target=template_release arch=universal
```

## Output Location

Compiled libraries go to:
```
demo/addons/markov_names/bin/
├── libmarkov_names.windows.template_debug.x86_64.dll
├── libmarkov_names.windows.template_release.x86_64.dll
└── ...
```

## Testing

```powershell
# Open demo project
cd demo
godot project.godot
```

Or run the demo scene directly - it will:
1. Create a FrequencyMap
2. Train it with sample names
3. Save it as a resource
4. Generate names using the saved resource

Check the Godot console for output!

## Troubleshooting

**"godot-cpp not found"**
```powershell
git submodule update --init --recursive
```

**Build errors on Windows**
- Use "x64 Native Tools Command Prompt for VS"
- Or ensure MinGW is in PATH

**"Class not found" in Godot**
- Check that `.gdextension` file exists
- Ensure `.dll`/`.so` was built successfully
- Restart Godot
