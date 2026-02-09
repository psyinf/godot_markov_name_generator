#ifndef MARKOV_FREQUENCY_MAP_WRAPPER_H
#define MARKOV_FREQUENCY_MAP_WRAPPER_H

#include <godot_cpp/classes/resource.hpp>
#include <godot_cpp/variant/string.hpp>
#include <godot_cpp/variant/packed_string_array.hpp>
#include <godot_cpp/variant/dictionary.hpp>
#include <vector>
#include <string>
#include <memory>

// Forward declare internal implementation
namespace markov {
    class FrequencyMap;
}

namespace godot {

/// @brief Godot Resource wrapper for markov::FrequencyMap
/// @details Thin wrapper using PIMPL to hide C++ implementation from Godot.
/// Can be saved as .tres files and reused across projects.
class MarkovFrequencyMap : public Resource {
    GDCLASS(MarkovFrequencyMap, Resource)

private:
    std::unique_ptr<markov::FrequencyMap> impl;  // PIMPL pattern - actual implementation

protected:
    static void _bind_methods();

public:
    MarkovFrequencyMap();
    MarkovFrequencyMap(int depth);
    ~MarkovFrequencyMap();

    // Godot API
    void add(const String &word);
    void clear();
    int get_depth() const;
    void set_depth(int depth);
    void load_from_file(const String &path);
    int size() const;
    
    // Resource serialization
    Dictionary get_data() const;
    void set_data(const Dictionary &data);
    
    // Internal access (not exposed to GDScript)
    markov::FrequencyMap* get_impl() const { return impl.get(); }
};

} // namespace godot

#endif // MARKOV_FREQUENCY_MAP_WRAPPER_H
