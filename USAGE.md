# Using Markov Names in Your Godot Project

## Step 1: Build the Extension

```bash
cd godot-markov-names

# Initialize godot-cpp submodule (first time only)
git submodule update --init --recursive

# Build for your platform
scons platform=windows target=template_debug    # Windows development
scons platform=windows target=template_release  # Windows release

# Or for other platforms:
# scons platform=linux target=template_debug
# scons platform=macos target=template_debug
```

This creates the compiled library in `demo/addons/markov_names/bin/`

## Step 2: Copy to Your Project

Copy the entire addon folder to your Godot project:

```
YourProject/
  addons/
    markov_names/           ← Copy this whole folder
      bin/
        libmarkov_names.*.dll
      markov_names.gdextension
```

The extension will load automatically when you open your project in Godot.

## Step 3: Train a Model (One-Time Setup)

Create a training script or tool scene:

```gdscript
# trainer.gd
extends Node

func train_model():
    # Create frequency map with desired depth
    var freq_map = MarkovFrequencyMap.new(3)  # trigrams
    
    # Load training data from a text file
    freq_map.load_from_file("res://data/source_names.txt")
    
    # Or add words manually:
    # freq_map.add("Alexander")
    # freq_map.add("Catherine")
    # ...
    
    # Save the trained model
    ResourceSaver.save(freq_map, "res://models/fantasy_names.tres")
    print("Model trained and saved!")
```

Your `source_names.txt` can be simple text with one name per line:
```
Alexander
Alexandra
Benjamin
Catherine
Christopher
...
```

## Step 4: Use in Your Game

```gdscript
extends Node

var generator: MarkovGenerator

func _ready():
    # Load the trained model
    var model = load("res://models/fantasy_names.tres")
    
    # Create generator
    generator = MarkovGenerator.new(model)
    
    # Generate names
    var npc_name = generator.generate(4, 10)
    print("NPC name: ", npc_name)
    
    # Generate batch for character creation screen
    var names = generator.generate_batch(20, 5, 12)
    for name in names:
        print(name)
```

## API Reference

### MarkovFrequencyMap

**Constructor:**
- `MarkovFrequencyMap.new(depth: int = 3)` - Create with n-gram depth (1-10)

**Methods:**
- `add(word: String)` - Add a training word
- `load_from_file(path: String)` - Load words from text file (one per line)
- `clear()` - Clear all data
- `size() -> int` - Number of unique n-grams
- `get_depth() -> int` - Get the n-gram depth (read-only)

### MarkovGenerator

**Constructor:**
- `MarkovGenerator.new(frequency_map: MarkovFrequencyMap, seed: int = random)` - Create generator with model

**Methods:**
- `generate(min_length: int, max_length: int) -> String` - Generate one name
- `generate_batch(count: int, min_length: int, max_length: int) -> PackedStringArray` - Generate multiple names
- `set_seed(seed: int)` - Set random seed for reproducible results
- `get_seed() -> int` - Get current seed

## Tips

**Depth Selection:**
- `depth=2` (bigrams): More varied but less coherent names
- `depth=3` (trigrams): **Recommended** - good balance
- `depth=4+`: More similar to training data, needs larger dataset

**Training Data:**
- Use 50+ examples minimum
- More data = better variety
- Keep examples in similar style (all fantasy, all sci-fi, etc.)

**Performance:**
- Trained models are small (few KB typically)
- Generation is very fast (microseconds)
- You can have multiple models loaded simultaneously
- One generator per model is recommended

**Example Use Cases:**
- NPC name generation
- Procedural location names
- Random item/weapon names
- Dynamically generated character names
- Placeholder text generation
