#include "markov_generator.h"
#include "markov_frequency_map.h"
#include "../internal/markov_core.h"

#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/variant/utility_functions.hpp>
#include <random>

using namespace godot;

MarkovGenerator::MarkovGenerator() {
    std::random_device rd;
    seed = rd();
}

MarkovGenerator::MarkovGenerator(const Ref<MarkovFrequencyMap> &map) : frequency_map(map) {
    std::random_device rd;
    seed = rd();
}

void MarkovGenerator::_bind_methods() {
    ClassDB::bind_method(D_METHOD("set_seed", "seed"), &MarkovGenerator::set_seed);
    ClassDB::bind_method(D_METHOD("get_seed"), &MarkovGenerator::get_seed);
    ADD_PROPERTY(PropertyInfo(Variant::INT, "seed"), "set_seed", "get_seed");
    
    ClassDB::bind_method(D_METHOD("set_frequency_map", "map"), &MarkovGenerator::set_frequency_map);
    ClassDB::bind_method(D_METHOD("get_frequency_map"), &MarkovGenerator::get_frequency_map);
    ADD_PROPERTY(PropertyInfo(Variant::OBJECT, "frequency_map", PROPERTY_HINT_RESOURCE_TYPE, "MarkovFrequencyMap"), "set_frequency_map", "get_frequency_map");

    ClassDB::bind_method(D_METHOD("generate", "min_length", "max_length"), 
                         &MarkovGenerator::generate);
    ClassDB::bind_method(D_METHOD("generate_batch", "count", "min_length", "max_length"), 
                         &MarkovGenerator::generate_batch);
}

void MarkovGenerator::set_seed(int s) {
    seed = static_cast<unsigned int>(s);
}

int MarkovGenerator::get_seed() const {
    return static_cast<int>(seed);
}

void MarkovGenerator::set_frequency_map(const Ref<MarkovFrequencyMap> &map) {
    frequency_map = map;
}

Ref<MarkovFrequencyMap> MarkovGenerator::get_frequency_map() const {
    return frequency_map;
}

String MarkovGenerator::generate(int min_length, int max_length) {
    if (frequency_map.is_null()) {
        ERR_PRINT("MarkovGenerator: frequency_map is not set");
        return "";
    }
    
    // Get the internal C++ implementation
    markov::FrequencyMap* impl = frequency_map->get_impl();
    if (!impl || impl->size() == 0) {
        ERR_PRINT("MarkovGenerator: FrequencyMap is empty");
        return "";
    }
    
    // Use the pure C++ generation function
    std::string cpp_name = markov::generate_name(*impl, min_length, max_length, seed);
    seed++;  // Increment seed for next generation
    
    return String(cpp_name.c_str());
}

PackedStringArray MarkovGenerator::generate_batch(int count, int min_length, int max_length) {
    PackedStringArray result;
    for (int i = 0; i < count; i++) {
        result.push_back(generate(min_length, max_length));
    }
    return result;
}
