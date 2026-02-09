#include "markov_frequency_map.h"
#include "../internal/markov_core.h"

#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/classes/file_access.hpp>
#include <godot_cpp/variant/utility_functions.hpp>
#include <godot_cpp/variant/array.hpp>

using namespace godot;

MarkovFrequencyMap::MarkovFrequencyMap() 
    : impl(std::make_unique<markov::FrequencyMap>(3)) {
}

MarkovFrequencyMap::MarkovFrequencyMap(int depth) 
    : impl(std::make_unique<markov::FrequencyMap>(depth)) {
}

MarkovFrequencyMap::~MarkovFrequencyMap() = default;

void MarkovFrequencyMap::_bind_methods() {
    ClassDB::bind_method(D_METHOD("add", "word"), &MarkovFrequencyMap::add);
    ClassDB::bind_method(D_METHOD("clear"), &MarkovFrequencyMap::clear);
    ClassDB::bind_method(D_METHOD("load_from_file", "path"), &MarkovFrequencyMap::load_from_file);
    ClassDB::bind_method(D_METHOD("size"), &MarkovFrequencyMap::size);
    
    ClassDB::bind_method(D_METHOD("get_depth"), &MarkovFrequencyMap::get_depth);
    ClassDB::bind_method(D_METHOD("set_depth", "depth"), &MarkovFrequencyMap::set_depth);
    ADD_PROPERTY(PropertyInfo(Variant::INT, "depth"), "set_depth", "get_depth");
    
    ClassDB::bind_method(D_METHOD("get_data"), &MarkovFrequencyMap::get_data);
    ClassDB::bind_method(D_METHOD("set_data", "data"), &MarkovFrequencyMap::set_data);
    ADD_PROPERTY(PropertyInfo(Variant::DICTIONARY, "data", PROPERTY_HINT_NONE, "", PROPERTY_USAGE_STORAGE), 
                 "set_data", "get_data");
}

void MarkovFrequencyMap::add(const String &word) {
    std::string cpp_word = word.utf8().get_data();
    impl->add(cpp_word);
}

void MarkovFrequencyMap::clear() {
    impl->clear();
}

int MarkovFrequencyMap::get_depth() const {
    return impl->get_depth();
}

void MarkovFrequencyMap::set_depth(int depth) {
    impl = std::make_unique<markov::FrequencyMap>(depth);
}

void MarkovFrequencyMap::load_from_file(const String &path) {
    Ref<FileAccess> file = FileAccess::open(path, FileAccess::READ);
    if (file.is_null()) {
        ERR_PRINT(vformat("Failed to open file: %s", path));
        return;
    }

    while (!file->eof_reached()) {
        String line = file->get_line();
        if (line.length() > 0) {
            add(line);
        }
    }
}

int MarkovFrequencyMap::size() const {
    return impl->size();
}

Dictionary MarkovFrequencyMap::get_data() const {
    Dictionary result;
    result["depth"] = impl->get_depth();
    
    // Serialize the frequency table
    const markov::FrequencyTable& table = impl->get_table();
    Dictionary table_dict;
    
    for (const auto& entry : table) {
        Dictionary letter_freq;
        for (const auto& letter_entry : entry.second) {
            Dictionary freq;
            freq["start"] = letter_entry.second.start;
            freq["within"] = letter_entry.second.within;
            freq["end"] = letter_entry.second.end;
            letter_freq[String::chr(letter_entry.first)] = freq;
        }
        table_dict[String(entry.first.c_str())] = letter_freq;
    }
    
    result["table"] = table_dict;
    return result;
}

void MarkovFrequencyMap::set_data(const Dictionary &data) {
    if (!data.has("depth") || !data.has("table")) {
        return;
    }

    // Reconstruct the frequency table
    impl->clear();
    // Note: depth is immutable, we're assuming saved depth matches
    
    Dictionary table_dict = data["table"];
    markov::FrequencyTable table;
    
    Array keys = table_dict.keys();
    for (int i = 0; i < keys.size(); i++) {
        String key_str = keys[i];
        std::string cpp_key = key_str.utf8().get_data();
        
        Dictionary letter_freq = table_dict[key_str];
        Array letter_keys = letter_freq.keys();
        
        for (int j = 0; j < letter_keys.size(); j++) {
            String letter_str = letter_keys[j];
            char letter = letter_str.utf8().get_data()[0];
            
            Dictionary freq = letter_freq[letter_str];
            markov::Frequency f;
            f.start = freq["start"];
            f.within = freq["within"];
            f.end = freq["end"];
            
            table[cpp_key][letter] = f;
        }
    }
    
    impl->set_table(table);
}
