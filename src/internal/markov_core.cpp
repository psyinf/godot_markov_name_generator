#include "markov_core.h"
#include <algorithm>
#include <cctype>
#include <random>

namespace markov {

FrequencyMap::FrequencyMap(int d) : depth(d) {
    if (depth < 1) depth = 1;
}

void FrequencyMap::set_table(const FrequencyTable& table) {
    frequency_map = table;
}

void FrequencyMap::clear() {
    frequency_map.clear();
}

void FrequencyMap::add(const std::string &word) {
    std::string current_word;
    for (char c : word) {
        if (c == ' ' || c == ',' || c == '-' || c == ':') {
            if (!current_word.empty() && filter_word(current_word)) {
                add_word(current_word);
                current_word.clear();
            }
        } else {
            current_word += c;
        }
    }
    if (!current_word.empty() && filter_word(current_word)) {
        add_word(current_word);
    }
}

bool FrequencyMap::filter_word(std::string &word) {
    word.erase(std::remove_if(word.begin(), word.end(), 
        [](char c) { return c < 0 || !std::isalpha(static_cast<unsigned char>(c)); }), 
        word.end());

    if (word.length() < static_cast<size_t>(depth)) {
        return false;
    }

    std::transform(word.begin(), word.end(), word.begin(),
        [](unsigned char c) { return std::tolower(c); });

    return true;
}

void FrequencyMap::add_word(const std::string &word) {
    for (size_t i = 0; i < word.size() - depth; i++) {
        std::string substring = word.substr(i, depth);
        char next_letter = word[i + depth];

        if (i == 0) {
            add_frequency(substring, next_letter, {1, 0, 0});
        } else if (i == word.size() - depth - 1) {
            add_frequency(substring, next_letter, {0, 0, 1});
        } else {
            add_frequency(substring, next_letter, {0, 1, 0});
        }
    }
}

void FrequencyMap::add_frequency(const std::string &key, char letter, const Frequency &freq) {
    Frequency &current = frequency_map[key][letter];
    current.start += freq.start;
    current.within += freq.within;
    current.end += freq.end;
}

std::string FrequencyMap::key_at(int index) const {
    if (index < 0 || index >= static_cast<int>(frequency_map.size())) {
        return "";
    }

    auto it = frequency_map.begin();
    std::advance(it, index);
    return it->first;
}

int FrequencyMap::size() const {
    return static_cast<int>(frequency_map.size());
}

std::vector<std::string> FrequencyMap::get_start_states() const {
    std::vector<std::string> result;
    for (const auto &pair : frequency_map) {
        result.push_back(pair.first);
    }
    return result;
}

std::vector<char> FrequencyMap::get_next_states(const std::string &key, Position pos) const {
    auto it = frequency_map.find(key);
    if (it == frequency_map.end()) {
        return {};
    }

    std::vector<char> result;
    const LetterFrequency &letter_freq = it->second;

    for (const auto &pair : letter_freq) {
        char letter = pair.first;
        const Frequency &freq = pair.second;

        int count = 0;
        switch (pos) {
            case Position::Start:
                count = freq.start;
                break;
            case Position::Within:
                count = freq.within;
                break;
            case Position::End:
                count = freq.end;
                break;
        }

        if (count == 0) count = 1;

        for (int i = 0; i < count; i++) {
            result.push_back(letter);
        }
    }

    return result;
}

// Pure C++ name generation
static bool is_vowel(char c) {
    return c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u';
}

std::string generate_name(
    const FrequencyMap& freq_map,
    int min_length,
    int max_length,
    unsigned int seed
) {
    if (freq_map.size() == 0) {
        return "";
    }

    std::mt19937 rng(seed);
    
    int map_size = freq_map.size();
    std::uniform_int_distribution<int> start_dist(0, map_size - 1);
    std::string start = freq_map.key_at(start_dist(rng));
    
    std::uniform_int_distribution<int> length_dist(min_length, max_length);
    int word_length = length_dist(rng);
    std::string name = start;

    for (int i = 0; i < word_length; i++) {
        Position pos;
        if (i == 0) {
            pos = Position::Start;
        } else if (i == word_length - 1) {
            pos = Position::End;
        } else {
            pos = Position::Within;
        }

        std::vector<char> freq = freq_map.get_next_states(start, pos);
        if (freq.empty()) {
            break;
        }

        std::uniform_int_distribution<size_t> char_dist(0, freq.size() - 1);
        name += freq[char_dist(rng)];
        
        int depth = freq_map.get_depth();
        int start_pos = static_cast<int>(name.size()) - depth;
        if (start_pos < 0) start_pos = 0;
        start = name.substr(start_pos, depth);
    }

    // Post-processing
    if (name.length() >= 2) {
        if (!is_vowel(name[0]) && !is_vowel(name[1])) {
            name[1] = static_cast<char>(std::toupper(name[1]));
            name.insert(1, "'");
        }
    }

    if (name.length() > 0) {
        name[0] = static_cast<char>(std::toupper(name[0]));
    }

    return name;
}

} // namespace markov
