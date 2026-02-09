# Quick Build Guide

## Prerequisites

1. **Python 3.6+** and **SCons**
   ```powershell
   pip install scons
   ```

2. **C++ Compiler**
   - Windows: Visual Studio 2019+ or MinGW
   - Linux: GCC 9+ or Clang
   - macOS: Xcode

3. **Git** (for submodules)

## Initial Setup

```powershell
# Initialize godot-cpp submodule
git submodule add -b 4.2 https://github.com/godotengine/godot-cpp.git
git submodule update --init --recursive
```

## Build Commands

### Windows

```powershell
# Debug
scons platform=windows target=template_debug

# Release
scons platform=windows target=template_release

# Both
scons platform=windows target=template_debug && scons platform=windows target=template_release
```

### Linux

```bash
scons platform=linux target=template_debug
scons platform=linux target=template_release
```

### macOS

```bash
scons platform=macos target=template_debug arch=universal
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
