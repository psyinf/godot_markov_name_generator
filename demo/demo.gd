extends Node

func _ready():
	print("=== Markov Name Generator Demo ===\n")
	
	# Create a frequency map with depth 2
	var freq_map = MarkovFrequencyMap.new()
	freq_map.depth = 2  # Use bigrams
	
	# Train with sample names
	var training_names = [
		"Alexander", "Alexandra", "Alexis",
		"Benjamin", "Benedict", "Bethany",
		"Catherine", "Christopher", "Christine"
	]
	
	print("Training with names:")
	for name in training_names:
		print("  - ", name)
		freq_map.add(name)
	
	print("\nFrequency map size: ", freq_map.size())
	
	# Save the trained model
	var save_path = "res://name_model.tres"
	var err = ResourceSaver.save(freq_map, save_path)
	if err == OK:
		print("Saved model to: ", save_path)
	else:
		print("Failed to save model!")
	
	# Create a generator with the frequency map
	var generator = MarkovGenerator.new()
	generator.frequency_map = freq_map
	generator.set_seed(12345)  # For reproducible results
	
	# Generate names
	print("\n--- Generated Names ---")
	for i in range(10):
		var name = generator.generate(4, 10)
		print(i + 1, ". ", name)
	
	# Batch generation
	print("\n--- Batch Generation (20 names) ---")
	var batch = generator.generate_batch(20, 4, 10)
	for i in range(batch.size()):
		print(i + 1, ". ", batch[i])
	
	# Test loading from file
	print("\n--- Loading Model from File ---")
	var loaded_map = load(save_path)
	if loaded_map:
		print("Loaded model successfully!")
		print("Depth: ", loaded_map.get_depth())
		print("Size: ", loaded_map.size())
		
		# Use with a new generator
		var gen2 = MarkovGenerator.new()
		gen2.frequency_map = loaded_map
		var name2 = gen2.generate(5, 8)
		print("Generated from loaded model: ", name2)
	else:
		print("Failed to load model!")
