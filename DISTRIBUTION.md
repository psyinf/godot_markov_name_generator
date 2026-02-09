# Distributing Markov Names Extension

## Pre-built Binaries for Distribution

To share with users who don't want to build from source, you need to:

### 1. Build for All Platforms

**Windows:**
```bash
scons platform=windows target=template_debug
scons platform=windows target=template_release
```

**Linux (requires Linux machine or Docker):**
```bash
scons platform=linux target=template_debug
scons platform=linux target=template_release
```

**macOS (requires macOS machine):**
```bash
scons platform=macos target=template_debug arch=universal
scons platform=macos target=template_release arch=universal
```

All binaries are automatically placed in `demo/addons/markov_names/bin/`

### 2. Create Distribution Package

Package the addon folder with all binaries:

```
markov_names/
  bin/
    libmarkov_names.windows.template_debug.x86_64.dll
    libmarkov_names.windows.template_release.x86_64.dll
    libmarkov_names.linux.template_debug.x86_64.so
    libmarkov_names.linux.template_release.x86_64.so
    libmarkov_names.macos.template_debug.universal.framework/
    libmarkov_names.macos.template_release.universal.framework/
  markov_names.gdextension
  LICENSE  (optional but recommended)
  README.md (optional - usage instructions)
```

### 3. Distribution Options

#### Option A: GitHub Releases (Recommended)

1. Create a release tag:
```bash
git tag v1.0.0
git push origin v1.0.0
```

2. Go to GitHub → Releases → Create Release
3. Attach `markov_names.zip` containing the addon folder
4. Users download and extract to `addons/markov_names/`

**Download Instructions for Users:**
```
1. Download markov_names.zip from Releases
2. Extract to your_project/addons/
3. Restart Godot
```

#### Option B: Godot Asset Library

1. Prepare `asset.cfg`:
```ini
[asset]
name="Markov Name Generator"
description="C++ powered procedural name generation using Markov chains"
author="YourName"
version="1.0"
license="MIT"
godot_version="4.2"
```

2. Create repository structure:
```
/
  addons/
    markov_names/
      (all your files)
  README.md
  LICENSE
  asset.cfg  ← At root!
```

3. Submit to [Godot Asset Library](https://godotengine.org/asset-library/asset)

Users can then install directly from Godot Editor → AssetLib

#### Option C: itch.io

1. Zip the addon folder
2. Upload to itch.io as "Godot Plugin"
3. Set appropriate tags (Godot, Plugin, GDExtension)

### 4. Cross-Platform Build with Docker

If you don't have access to all platforms, use Docker for Linux builds:

**Linux build on Windows/Mac:**
```bash
docker run --rm -v ${PWD}:/project -w /project godotengine/godot-ci:4.2 \
  bash -c "apt-get update && apt-get install -y python3-pip && \
           pip3 install scons && \
           scons platform=linux target=template_debug && \
           scons platform=linux target=template_release"
```

### 5. GitHub Actions (Automated Builds)

Create `.github/workflows/build.yml`:

```yaml
name: Build GDExtension

on:
  push:
    tags:
      - 'v*'

jobs:
  build-windows:
    runs-on: windows-latest
    steps:
      - uses: actions/checkout@v3
        with:
          submodules: recursive
      - uses: actions/setup-python@v4
        with:
          python-version: '3.x'
      - name: Install SCons
        run: pip install scons
      - name: Build
        run: |
          scons platform=windows target=template_debug
          scons platform=windows target=template_release
      - uses: actions/upload-artifact@v3
        with:
          name: windows-binaries
          path: demo/addons/markov_names/bin/*.dll

  build-linux:
    runs-on: ubuntu-latest
    steps:
      - uses: actions/checkout@v3
        with:
          submodules: recursive
      - uses: actions/setup-python@v4
        with:
          python-version: '3.x'
      - name: Install dependencies
        run: |
          sudo apt-get update
          sudo apt-get install -y build-essential scons
      - name: Build
        run: |
          scons platform=linux target=template_debug
          scons platform=linux target=template_release
      - uses: actions/upload-artifact@v3
        with:
          name: linux-binaries
          path: demo/addons/markov_names/bin/*.so

  build-macos:
    runs-on: macos-latest
    steps:
      - uses: actions/checkout@v3
        with:
          submodules: recursive
      - uses: actions/setup-python@v4
        with:
          python-version: '3.x'
      - name: Install SCons
        run: pip install scons
      - name: Build
        run: |
          scons platform=macos target=template_debug arch=universal
          scons platform=macos target=template_release arch=universal
      - uses: actions/upload-artifact@v3
        with:
          name: macos-binaries
          path: demo/addons/markov_names/bin/*.framework

  release:
    needs: [build-windows, build-linux, build-macos]
    runs-on: ubuntu-latest
    steps:
      - uses: actions/checkout@v3
      - uses: actions/download-artifact@v3
      - name: Package addon
        run: |
          mkdir -p package/addons/markov_names/bin
          cp -r demo/addons/markov_names/markov_names.gdextension package/addons/markov_names/
          cp -r windows-binaries/* package/addons/markov_names/bin/
          cp -r linux-binaries/* package/addons/markov_names/bin/
          cp -r macos-binaries/* package/addons/markov_names/bin/
          cd package && zip -r ../markov_names.zip addons/
      - name: Create Release
        uses: softprops/action-gh-release@v1
        with:
          files: markov_names.zip
        env:
          GITHUB_TOKEN: ${{ secrets.GITHUB_TOKEN }}
```

Now pushing a tag automatically builds for all platforms and creates a release!

### 6. File Size Optimization

Compiled binaries can be large. To reduce size:

```bash
# Strip debug symbols from release builds
strip demo/addons/markov_names/bin/*.so  # Linux
strip demo/addons/markov_names/bin/*.dll # Windows (with MinGW strip)
```

Or build with optimization flags in SCons:
```bash
scons platform=linux target=template_release optimize=speed
```

### 7. Documentation for Users

Include a `README.md` in the addon:

```markdown
# Markov Name Generator

## Installation

1. Download from [Releases](link)
2. Extract to `your_project/addons/`
3. Restart Godot

## Quick Start

See [USAGE.md](link) for full documentation.
```

### Typical Distribution Checklist

- [ ] Build for Windows (debug + release)
- [ ] Build for Linux (debug + release)
- [ ] Build for macOS (debug + release)
- [ ] Test on each platform
- [ ] Create README.md with installation instructions
- [ ] Add LICENSE file
- [ ] Create GitHub release with zip
- [ ] Tag version in git
- [ ] (Optional) Submit to Asset Library
- [ ] Update documentation with download link
