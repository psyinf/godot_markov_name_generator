extends Control

var freq_map: MarkovFrequencyMap
var generator: MarkovGenerator
const MODEL_PATH = "user://trained_names.tres"
const NAMES_FILE = "res://data/boys.txt"

func _ready():
	print("=== Markov Name Generator Demo ===\n")
	
	# Load names from file
	var names = load_names_from_file(NAMES_FILE)
	if names.is_empty():
		print("ERROR: Failed to load names from file!")
		return
	
	print("Loaded %d names from %s" % [names.size(), NAMES_FILE])
	
	# Create frequency map and train it
	freq_map = MarkovFrequencyMap.new()
	freq_map.depth = 3
	
	print("\nTraining frequency map with depth %d..." % freq_map.depth)
	for name in names:
		freq_map.add(name)
	
	print("Training complete! Patterns learned: %d" % freq_map.size())
	
	# Save the trained model as a resource
	var save_result = ResourceSaver.save(freq_map, MODEL_PATH)
	if save_result == OK:
		print("Saved trained model to: %s" % MODEL_PATH)
	else:
		print("ERROR: Failed to save model (error code: %d)" % save_result)
	
	# Create generator and generate names
	generator = MarkovGenerator.new()
	generator.frequency_map = freq_map
	generator.set_seed(12345)  # For reproducible results
	
	# Generate some names to console
	print("\n--- Generated Names (min: 4, max: 10 chars) ---")
	for i in range(20):
		var name = generator.generate(4, 10)
		print("%2d. %s" % [i + 1, name])
	
	print("\nDemo complete!")

func load_names_from_file(path: String) -> PackedStringArray:
	var names = PackedStringArray()
	var file = FileAccess.open(path, FileAccess.READ)
	
	if not file:
		print("ERROR: Could not open file: %s" % path)
		return names
	
	while not file.eof_reached():
		var line = file.get_line().strip_edges()
		if line.length() > 0:
			names.append(line)
	
	file.close()
	return names
