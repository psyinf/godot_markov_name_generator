# Godot Asset Library Submission Guide

## Overview
This guide walks through submitting the Markov Name Generator to the official Godot Asset Library, making it easy for users to install directly from the Godot Editor.

## Prerequisites

1. **GitHub Repository** - Must be public and contain the addon
2. **Built Binaries** - All platforms (Windows, Linux, macOS)
3. **Godot Account** - Sign in at https://godotengine.org
4. **Icon** - 256x256 PNG for the asset library

## Required Files

Your repository needs these files for Asset Library submission:

### 1. plugin.cfg (Required)

Located at `addons/markov_names/plugin.cfg`:

```ini
[plugin]
name="Markov Name Generator"
description="C++ powered procedural name generation using Markov chains for fantasy names, locations, and more."
author="Your Name"
version="1.0.0"
script=""
```

**Note:** The `script` field can be empty for GDExtensions (no GDScript initialization needed).

### 2. Repository Structure

```
MarkovNameGen/
├── addons/
│   └── markov_names/
│       ├── bin/               # Pre-built binaries
│       ├── plugin.cfg         # Required!
│       └── markov_names.gdextension
├── README.md
├── LICENSE
└── icon.png                   # Optional: 256x256 icon
```

### 3. Icon (Recommended)

- 256x256 PNG format
- Represents your extension
- Shown in Asset Library browser
- Can be placed at repository root

## Submission Process

### Step 1: Prepare Your Repository

1. **Create plugin.cfg** in `addons/markov_names/`
2. **Ensure binaries are present** - Run GitHub Actions or build locally
3. **Add LICENSE file** - Asset Library requires a license (MIT, Apache, etc.)
4. **Create an icon** (optional but recommended)

### Step 2: Test Installation from GitHub

Before submitting, test that users can install from GitHub:

1. In Godot, go to **AssetLib** tab
2. Try installing from GitHub manually:
   - Download ZIP from your repo
   - Extract `addons/markov_names/` to a test project
   - Verify it works

### Step 3: Submit to Asset Library

1. **Go to Asset Library:**
   - Visit https://godotengine.org/asset-library/asset
   - Click "Submit Asset" or go to your account and select "Submit Assets"

2. **Fill out the form:**

   - **Asset Name:** `Markov Name Generator`
   - **Category:** `Scripts` or `Misc`
   - **Godot Version:** `4.2` (or your target version)
   - **Version String:** `1.0.0`
   - **Repository URL:** `https://github.com/yourusername/MarkovNameGen`
   - **Download Commit/Tag:** `v1.0.0` (or main branch hash)
   - **Icon URL:** `https://raw.githubusercontent.com/yourusername/MarkovNameGen/main/icon.png`
   - **License:** `MIT` (or your choice)
   - **Description:**
     ```
     A high-performance GDExtension for procedural name generation using Markov chains.
     
     Features:
     - C++ powered for maximum performance
     - Generate fantasy names, locations, and more
     - Train on custom datasets
     - Export/import trained models
     - Works with Godot 4.2+
     
     Includes pre-built binaries for Windows, Linux, and macOS.
     ```
   - **Browse URL:** `https://github.com/yourusername/MarkovNameGen`
   - **Issues URL:** `https://github.com/yourusername/MarkovNameGen/issues`

3. **Download Provider:**
   - Select **GitHub**
   - Enter repository path: `yourusername/MarkovNameGen`

4. **Preview Images (Optional):**
   - Screenshots showing the extension in use
   - Drag and drop or provide URLs

### Step 4: Wait for Review

- Asset Library moderators review submissions
- Usually takes 1-7 days
- You'll receive email notification
- May request changes or clarifications

### Step 5: Updates

To update your asset:

1. Create a new GitHub release with updated tag (e.g., `v1.1.0`)
2. Go to Asset Library → Your Assets → Edit
3. Update version string and download commit/tag
4. Submit for review again

## Best Practices

### README.md

Include clear installation and usage instructions:

```markdown
# Markov Name Generator

## Installation

### From Asset Library (Recommended)
1. Open Godot Editor
2. Go to AssetLib tab
3. Search "Markov Name Generator"
4. Click Download → Install

### Manual Installation
1. Download from [Releases](https://github.com/yourusername/MarkovNameGen/releases)
2. Extract to `your_project/addons/`
3. Restart Godot

## Quick Start
...
```

### Versioning

- Use semantic versioning: `MAJOR.MINOR.PATCH`
- Tag releases in git: `git tag v1.0.0 && git push --tags`
- Update `plugin.cfg` version with each release

### Pre-built Binaries

**Critical:** Include all platform binaries in your repository for Asset Library users:

```
addons/markov_names/bin/
├── libmarkov_names.windows.template_debug.x86_64.dll
├── libmarkov_names.windows.template_release.x86_64.dll
├── libmarkov_names.linux.template_debug.x86_64.so
├── libmarkov_names.linux.template_release.x86_64.so
├── libmarkov_names.macos.template_debug.universal.framework/
└── libmarkov_names.macos.template_release.universal.framework/
```

Users won't have build tools, so pre-built binaries are essential!

### Platform Coverage

- Always include Windows, Linux, and macOS
- Test on each platform before release
- Use GitHub Actions to ensure consistent builds

## Asset Library vs GitHub Releases

### Asset Library Pros:
- ✅ One-click install from Godot Editor
- ✅ Automatic updates notification
- ✅ Better discoverability
- ✅ Official Godot ecosystem

### GitHub Releases Pros:
- ✅ Faster publishing (no review wait)
- ✅ Better for beta/experimental versions
- ✅ More control over distribution

**Recommendation:** Use both!
- Asset Library for stable releases
- GitHub Releases for beta/dev versions

## Common Issues

### "No plugin.cfg found"
- Ensure `plugin.cfg` is in `addons/markov_names/`
- Check case sensitivity on Linux

### "Extension fails to load"
- Verify binaries are for correct Godot version
- Ensure `markov_names.gdextension` paths are correct
- Check all platforms have binaries

### "Asset not appearing in AssetLib"
- Review process takes time
- Check for rejection email
- Verify repository is public

### "Users can't download"
- Ensure repository is public
- Check download URL/tag is valid
- Binaries must be in repo, not just releases

## Checklist Before Submission

- [ ] `plugin.cfg` created with correct info
- [ ] All platform binaries included in repository
- [ ] README.md with clear installation instructions
- [ ] LICENSE file present
- [ ] Icon created (256x256 PNG)
- [ ] Tested installation manually
- [ ] GitHub repository is public
- [ ] Created a release tag (e.g., v1.0.0)
- [ ] Description written highlighting key features

## Resources

- **Asset Library:** https://godotengine.org/asset-library/asset
- **Submission Guidelines:** https://docs.godotengine.org/en/stable/community/asset_library/submitting_to_assetlib.html
- **Your Assets:** https://godotengine.org/user (after login)

## Example Successful GDExtensions

Browse these for inspiration:
- Search Asset Library for other GDExtensions
- Check their repository structure
- See how they document installation
