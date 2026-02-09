#pragma once
#include <string>
#include <vector>
#include <map>

/// @brief Pure C++ Markov chain implementation (no Godot dependencies)
/// @details This code can be used in any C++ project, not just Godot.
/// The Godot wrapper will adapt this to work with Godot's type system.

namespace markov {

struct Frequency {
    int start = 0;
    int within = 0;
    int end = 0;
};

enum class Position {
    Start,
    Within,
    End
};

using LetterFrequency = std::map<char, Frequency>;
using FrequencyTable = std::map<std::string, LetterFrequency>;

/// @brief Pure C++ frequency map for Markov chains
class FrequencyMap {
public:
    FrequencyMap(int depth = 3);
    
    void add(const std::string &word);
    void clear();
    
    std::string key_at(int index) const;
    int size() const;
    std::vector<std::string> get_start_states() const;
    std::vector<char> get_next_states(const std::string &key, Position pos) const;
    
    int get_depth() const { return depth; }
    
    // Serialization helpers
    const FrequencyTable& get_table() const { return frequency_map; }
    void set_table(const FrequencyTable& table);

private:
    bool filter_word(std::string &word);
    void add_word(const std::string &word);
    void add_frequency(const std::string &key, char letter, const Frequency &freq);
    
    FrequencyTable frequency_map;
    int depth;
};

/// @brief Pure C++ name generation
std::string generate_name(
    const FrequencyMap& freq_map,
    int min_length,
    int max_length,
    unsigned int seed
);

} // namespace markov
