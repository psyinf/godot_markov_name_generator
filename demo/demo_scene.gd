extends Control

var freq_map: MarkovFrequencyMap
var generator: MarkovGenerator
const MODEL_PATH = "user://trained_names.tres"

func _ready():
	# Create instances
	freq_map = MarkovFrequencyMap.new()
	freq_map.depth = 3
	generator = MarkovGenerator.new()
	
	# Train with sample data
	var names = [
		"Alexander", "Isabella", "Christopher", "Anastasia",
		"Maximilian", "Victoria", "Sebastian", "Evangeline",
		"Theodore", "Penelope", "Benjamin", "Seraphina"
	]
	
	for name in names:
		freq_map.add(name)
	
	# Save the trained model
	ResourceSaver.save(freq_map, MODEL_PATH)
	print("Trained model saved to: ", MODEL_PATH)
	print("Patterns learned: ", freq_map.size())
	
	# Generate some names using just the resource path!
	print("\nGenerated names:")
	var generated = generator.generate_batch(MODEL_PATH, 10, 4, 10)
	for name in generated:
		print("  ", name)
