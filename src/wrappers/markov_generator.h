#ifndef MARKOV_GENERATOR_WRAPPER_H
#define MARKOV_GENERATOR_WRAPPER_H

#include <godot_cpp/classes/ref_counted.hpp>
#include <godot_cpp/variant/string.hpp>
#include <godot_cpp/variant/packed_string_array.hpp>

// Forward declare
namespace godot {
    class MarkovFrequencyMap;
}

namespace godot {

/// @brief Godot wrapper for name generation
/// @details Generates names using an assigned FrequencyMap resource.
/// One generator per frequency map.
class MarkovGenerator : public RefCounted {
    GDCLASS(MarkovGenerator, RefCounted)

private:
    Ref<MarkovFrequencyMap> frequency_map;
    unsigned int seed;

protected:
    static void _bind_methods();

public:
    MarkovGenerator();
    MarkovGenerator(const Ref<MarkovFrequencyMap> &map);
    ~MarkovGenerator() = default;

    void set_seed(int seed);
    int get_seed() const;
    
    void set_frequency_map(const Ref<MarkovFrequencyMap> &map);
    Ref<MarkovFrequencyMap> get_frequency_map() const;

    /// @brief Generate a name using the assigned frequency map
    /// @param min_length Minimum length
    /// @param max_length Maximum length
    String generate(int min_length, int max_length);
    
    /// @brief Generate multiple names
    PackedStringArray generate_batch(int count, int min_length, int max_length);
};

} // namespace godot

#endif // MARKOV_GENERATOR_WRAPPER_H
