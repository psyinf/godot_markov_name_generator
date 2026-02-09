# Wrapper Pattern Architecture

This project demonstrates the **wrapper pattern** for integrating C++ code with Godot without modifying the original implementation.

## Directory Structure

```
godot-markov-names/
├── src/
│   ├── internal/                    # Pure C++ (zero Godot dependencies)
│   │   ├── markov_core.h           # C++ header
│   │   └── markov_core.cpp         # C++ implementation
│   │
│   ├── wrappers/                    # Godot adapters (thin layer)
│   │   ├── markov_frequency_map.h  # GDCLASS wrapper
│   │   ├── markov_frequency_map.cpp
│   │   ├── markov_generator.h
│   │   └── markov_generator.cpp
│   │
│   ├── register_types.h             # GDExtension registration
│   └── register_types.cpp
```

## Layer Responsibilities

### Internal Layer (`src/internal/`)

**Pure C++** - No Godot dependencies whatsoever.

```cpp
// This is YOUR original C++ code - completely unchanged!
namespace markov {
    class FrequencyMap {
        // Uses std::string, std::map, std::vector
        // No Godot types, no GDCLASS, nothing
    };
    
    std::string generate_name(const FrequencyMap& map, ...);
}
```

**Benefits:**
- ✅ Reusable in non-Godot projects
- ✅ Easy to unit test (standard C++ tests)
- ✅ No coupling to Godot's lifecycle
- ✅ Can be updated independently
- ✅ Portable across platforms

### Wrapper Layer (`src/wrappers/`)

**Thin Godot Adapters** - GDCLASS implementations that delegate to internal code.

```cpp
// Godot-facing wrapper
class MarkovFrequencyMap : public Resource {
    GDCLASS(MarkovFrequencyMap, Resource)
    
private:
    markov::FrequencyMap* impl;  // PIMPL: pointer to actual implementation
    
public:
    void add(const String &word) {
        // Type conversion: String → std::string
        std::string cpp_word = word.utf8().get_data();
        impl->add(cpp_word);  // Delegate to pure C++
    }
};
```

**Responsibilities:**
- Type conversion (String ↔ std::string, Array ↔ std::vector, etc.)
- Godot API exposure (_bind_methods)
- Resource serialization
- Error handling for Godot

## The PIMPL Pattern

**PIMPL** = Pointer to Implementation

```cpp
class MarkovFrequencyMap : public Resource {
private:
    markov::FrequencyMap* impl;  // ← The PIMPL
    
public:
    MarkovFrequencyMap() {
        impl = new markov::FrequencyMap(3);  // Create internal object
    }
    
    ~MarkovFrequencyMap() {
        delete impl;  // Clean up
        impl = nullptr;
    }
    
    // All public methods delegate to impl
    void add(const String &word) {
        impl->add(convert_to_std_string(word));
    }
};
```

**Why PIMPL?**
- ✅ Hides C++ implementation from Godot headers
- ✅ No Godot types leak into pure C++ code
- ✅ Binary compatibility (change internal code → no recompile needed)
- ✅ Clean separation of concerns

## Type Conversion Strategy

### Godot → C++

```cpp
void MarkovFrequencyMap::add(const String &word) {
    std::string cpp_word = word.utf8().get_data();
    impl->add(cpp_word);
}
```

### C++ → Godot

```cpp
String MarkovGenerator::generate(...) {
    std::string cpp_name = markov::generate_name(*impl, ...);
    return String(cpp_name.c_str());
}
```

### Complex Types

```cpp
Dictionary MarkovFrequencyMap::get_data() const {
    const markov::FrequencyTable& table = impl->get_table();
    
    Dictionary godot_dict;
    for (const auto &pair : table) {
        // Convert std::map → Dictionary
        godot_dict[String(pair.first.c_str())] = convert_value(pair.second);
    }
    return godot_dict;
}
```

## Adding New Systems

### Step 1: Write Pure C++ in `src/internal/`

```cpp
// src/internal/pathfinding.h
#pragma once
#include <vector>
#include <string>

namespace pathfinding {
    struct Node {
        float x, y;
    };
    
    class AStar {
    public:
        std::vector<Node> find_path(Node start, Node end);
    };
}
```

```cpp
// src/internal/pathfinding.cpp
#include "pathfinding.h"
// Your algorithm implementation - no Godot!
```

### Step 2: Create Wrapper in `src/wrappers/`

```cpp
// src/wrappers/astar_wrapper.h
#include <godot_cpp/classes/ref_counted.hpp>
#include <godot_cpp/variant/packed_vector2_array.hpp>

namespace pathfinding { class AStar; }  // Forward declare

class AStarWrapper : public RefCounted {
    GDCLASS(AStarWrapper, RefCounted)
    
private:
    pathfinding::AStar* impl;
    
protected:
    static void _bind_methods();
    
public:
    AStarWrapper();
    ~AStarWrapper();
    
    PackedVector2Array find_path(Vector2 start, Vector2 end);
};
```

```cpp
// src/wrappers/astar_wrapper.cpp
#include "astar_wrapper.h"
#include "../internal/pathfinding.h"

AStarWrapper::AStarWrapper() {
    impl = new pathfinding::AStar();
}

AStarWrapper::~AStarWrapper() {
    delete impl;
}

PackedVector2Array AStarWrapper::find_path(Vector2 start, Vector2 end) {
    // Convert Godot types → C++ types
    pathfinding::Node cpp_start{start.x, start.y};
    pathfinding::Node cpp_end{end.x, end.y};
    
    // Call pure C++ implementation
    std::vector<pathfinding::Node> cpp_path = impl->find_path(cpp_start, cpp_end);
    
    // Convert C++ types → Godot types
    PackedVector2Array godot_path;
    for (const auto& node : cpp_path) {
        godot_path.push_back(Vector2(node.x, node.y));
    }
    return godot_path;
}

void AStarWrapper::_bind_methods() {
    ClassDB::bind_method(D_METHOD("find_path", "start", "end"), 
                         &AStarWrapper::find_path);
}
```

### Step 3: Register in `src/register_types.cpp`

```cpp
#include "wrappers/astar_wrapper.h"

void initialize_markov_module(ModuleInitializationLevel p_level) {
    if (p_level != MODULE_INITIALIZATION_LEVEL_SCENE) return;
    
    ClassDB::register_class<MarkovFrequencyMap>();
    ClassDB::register_class<MarkovGenerator>();
    ClassDB::register_class<AStarWrapper>();  // ← Add your new wrapper
}
```

Done! Your pure C++ code remains untouched.

## Compile-Time Dependencies

```
register_types.cpp
    ↓ includes
wrappers/markov_frequency_map.h
    ↓ includes  
internal/markov_core.h (forward declaration only!)
```

The wrapper headers use **forward declarations** to avoid pulling in the full C++ implementation.

## Benefits of This Architecture

### 1. **Non-Invasive**
Your C++ code doesn't know Godot exists:
```cpp
// This can be used in Unity, Unreal, or anywhere!
namespace markov {
    std::string generate_name(const FrequencyMap& map, int min, int max, unsigned seed);
}
```

### 2. **Testable**
Write standard C++ unit tests:
```cpp
// test_markov.cpp (no Godot needed!)
#include "internal/markov_core.h"
#include <cassert>

void test_frequency_map() {
    markov::FrequencyMap map(3);
    map.add("test");
    assert(map.size() > 0);
}
```

### 3. **Portable**
```
internal/              ← Can be copied to any C++ project
wrappers/              ← Godot-specific adapters
wrappers_unity/        ← Unity-specific adapters (same internal code!)
wrappers_unreal/       ← Unreal-specific adapters (same internal code!)
```

### 4. **Maintainable**
```
Bug in algorithm? → Fix src/internal/markov_core.cpp
                 → Wrappers unchanged
                 → No Godot-specific changes needed

Godot API change? → Update src/wrappers/
                  → Internal code unchanged
```

### 5. **Scalable**
Add 10 more C++ systems:
- Write in `internal/`
- Create thin wrappers in `wrappers/`
- Register in `register_types.cpp`
- Internal code stays independent!

## Comparison to Other Approaches

### ❌ Direct Approach (Bad)
```cpp
class MarkovGenerator : public Resource {
    GDCLASS(MarkovGenerator, Resource)
    
    // Godot types everywhere in your algorithm!
    String generate(Dictionary freq_map, int min, int max) {
        Array keys = freq_map.keys();
        // Your algorithm is now coupled to Godot
        // Can't use this in other projects
    }
};
```

### ✅ Wrapper Approach (Good)
```cpp
// Pure C++ - portable, testable
namespace markov {
    std::string generate_name(const FrequencyMap& map, ...);
}

// Godot adapter - separate
class MarkovGenerator : public Resource {
    GDCLASS(MarkovGenerator, Resource)
    markov::FrequencyMap* impl;  // Delegates to pure C++
};
```

## Real-World Example

This is how professional engines work:

```
Game Engine:
    src/internal/physics/      ← Pure C++ physics engine
    src/internal/audio/        ← Pure C++ audio system
    src/internal/networking/   ← Pure C++ networking
    
    src/wrappers/godot/        ← Godot-specific wrappers
    src/wrappers/unity/        ← Unity-specific wrappers
    src/wrappers/unreal/       ← Unreal-specific wrappers
```

Same core code, multiple engine adapters!

## Summary

| Aspect | Internal Layer | Wrapper Layer |
|--------|---------------|---------------|
| Language | Pure C++ | C++ with Godot |
| Dependencies | STL only | godot-cpp |
| Types | std::string, std::vector | String, Array |
| Purpose | Algorithm | Godot API |
| Testable | Yes (C++ tests) | Via Godot |
| Portable | Yes | No (Godot only) |
| Changes | Rare | When Godot changes |

**Key Principle:** Keep your valuable C++ code pure, create throwaway wrappers for each engine.
