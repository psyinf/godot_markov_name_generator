# Markov Name Generator - GDExtension

A high-performance name generator using Markov chains to generate procedural names from training data.

## Project Structure

```
godot-markov-names/
├── src/
│   ├── internal/               # Pure C++ (no Godot dependencies)
│   │   ├── markov_core.h
│   │   └── markov_core.cpp
│   ├── wrappers/              # Godot wrappers (thin layer)
│   │   ├── markov_frequency_map.h
│   │   ├── markov_frequency_map.cpp
│   │   ├── markov_generator.h
│   │   └── markov_generator.cpp
│   ├── register_types.h
│   └── register_types.cpp
├── godot-cpp/                 # Godot C++ bindings (submodule)
├── demo/                      # Demo Godot project
└── SConstruct                 # Build script
```

## Architecture: Wrapper Pattern

### Internal Layer (`src/internal/`)
- **Pure C++ code** - No Godot dependencies
- **Your original algorithms** - Untouched, reusable
- **Easy to test** - Standard C++ tests
- **Portable** - Can be used in non-Godot projects

### Wrapper Layer (`src/wrappers/`)
- **Thin Godot wrappers** - GDCLASS implementations
- **Type conversion** - String ↔ std::string, etc.
- **Resource integration** - Save/load via Godot
- **API exposure** - What GDScript sees

## Benefits

✅ **Non-invasive** - Your C++ code stays clean  
✅ **Maintainable** - Clear separation of concerns  
✅ **Testable** - Test C++ code independently  
✅ **Reusable** - Use internal code in other projects  
✅ **Scalable** - Add more systems without touching existing code

## Installation

### Option 1: Pre-built Binaries (Recommended)

Download the latest release with pre-built binaries for Windows, Linux, and macOS:

1. Download `markov_names.zip` from [Releases](../../releases)
2. Extract to `your_project/addons/`
3. Restart Godot

### Option 2: Build from Source

```bash
# Clone with submodules
git clone --recursive https://github.com/psyinf/godot_markov_name_generator.git
cd godot_markov_name_generator

# Build
scons platform=windows target=template_debug

# Open demo
cd demo
godot project.godot
```

See [BUILD.md](BUILD.md) for detailed build instructions.

## Continuous Integration

This project uses GitHub Actions to automatically build binaries for all platforms:
- ✅ Windows (MSVC)
- ✅ Linux (GCC)
- ✅ macOS (Universal)

Builds run on every push and pull request. Tagged releases automatically create distributable packages.

## Usage

```gdscript
# Load a trained model
var model = load("res://models/fantasy_names.tres")

# Create generator with the model
var generator = MarkovGenerator.new(model)

# Generate names
var name = generator.generate(4, 10)  # min=4, max=10 chars
var batch = generator.generate_batch(20, 5, 12)  # 20 names
```

## Adding New Systems

To add a new C++ system:

1. **Write pure C++ in `src/internal/`**
   ```cpp
   // src/internal/my_system.h
   namespace mysystem {
       class MySystem {
           // Pure C++ - no Godot
       };
   }
   ```

2. **Create wrapper in `src/wrappers/`**
   ```cpp
   // src/wrappers/my_system_wrapper.h
   #include "internal/my_system.h"
   
   class MySystemWrapper : public RefCounted {
       GDCLASS(MySystemWrapper, RefCounted)
   private:
       mysystem::MySystem* impl;  // PIMPL
   };
   ```

3. **Register in `register_types.cpp`**
   ```cpp
   ClassDB::register_class<MySystemWrapper>();
   ```

Done! Your C++ code stays clean.

## Distribution & Asset Library

### For Contributors

- **Automatic Builds:** GitHub Actions builds all platforms automatically
- **Releases:** Tag with `v*` (e.g., `v1.0.0`) to trigger automatic release creation
- **Asset Library:** See [ASSET_LIBRARY.md](ASSET_LIBRARY.md) for submission guide

### For Users

- **Pre-built binaries** are available in [Releases](../../releases)
- **Asset Library** submission pending - will be installable directly from Godot Editor

See [DISTRIBUTION.md](DISTRIBUTION.md) for full distribution documentation.

## Documentation

- **[BUILD.md](BUILD.md)** - Complete build instructions
- **[USAGE.md](USAGE.md)** - API documentation and examples
- **[ARCHITECTURE.md](ARCHITECTURE.md)** - Design patterns and architecture
- **[DISTRIBUTION.md](DISTRIBUTION.md)** - Publishing and distribution
- **[ASSET_LIBRARY.md](ASSET_LIBRARY.md)** - Godot Asset Library submission guide
