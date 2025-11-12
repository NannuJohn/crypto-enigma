#include <algorithm>
#include <bitset>
#include <functional>  // For std::hash
#include <iostream>
#include <random>
#include <string>
#include <unordered_map>
#include <vector>
#include "words.h"

#include <FL/Fl.H>
#include <FL/Fl_Window.H>
#include <FL/Fl_Input.H>
#include <FL/Fl_Output.H>
#include <FL/Fl_Button.H>

struct Info {
    Fl_Input* seed_input;
    Fl_Input* hex_input;
    Fl_Input* word_fields[12];  // Using Fl_Input for both input and display
    Fl_Output* status_output;   // Optional status for errors
};

void encode_cb(Fl_Widget* w, void* param) {
    Info* info = reinterpret_cast<Info*>(param);
    
    std::string seed = info->seed_input->value();
    
    std::vector<std::string> input_words;
    for (int i = 0; i < 12; ++i) {
        input_words.push_back(info->word_fields[i]->value());
    }
    
    std::vector<std::string> word_list(words.begin(), words.end());
    
    size_t hash_seed = std::hash<std::string>{}(seed);
    
    std::mt19937 g(hash_seed);
    
    std::shuffle(word_list.begin(), word_list.end(), g);
    
    std::unordered_map<std::string, size_t> positions;
    for (size_t i = 0; i < word_list.size(); ++i) {
        positions[word_list[i]] = i;
    }
    
    std::vector<size_t> indices;
    bool error = false;
    for (const std::string& target : input_words) {
        auto it = positions.find(target);
        if (it != positions.end()) {
            indices.push_back(it->second);
        } else {
            info->hex_input->value("Error: Word not found");
            info->status_output->value("Encoding failed: Invalid word.");
            error = true;
            break;
        }
    }
    
    if (error) return;
    
    std::string binary;
    for (size_t idx : indices) {
        std::bitset<11> bits(idx);
        binary += bits.to_string();
    }
    
    std::string hex;
    for (size_t i = 0; i < binary.size(); i += 4) {
        std::string nibble = binary.substr(i, 4);
        int val = std::stoi(nibble, nullptr, 2);
        hex += "0123456789abcdef"[val];
    }
    
    info->hex_input->value(hex.c_str());
    info->status_output->value("Encoding successful.");
}

void decode_cb(Fl_Widget* w, void* param) {
    Info* info = reinterpret_cast<Info*>(param);
    
    std::string seed = info->seed_input->value();
    std::string hex = info->hex_input->value();
    
    if (hex.length() != 33) {
        for (int i = 0; i < 12; ++i) {
            info->word_fields[i]->value("Error: Hex code must be exactly 33 characters.");
        }
        info->status_output->value("Decoding failed: Invalid hex length.");
        return;
    }
    
    // Convert hex to binary string
    std::string binary;
    bool invalid_hex = false;
    for (char c : hex) {
        int val;
        if (c >= '0' && c <= '9') {
            val = c - '0';
        } else if (c >= 'a' && c <= 'f') {
            val = 10 + c - 'a';
        } else if (c >= 'A' && c <= 'F') {
            val = 10 + c - 'A';
        } else {
            invalid_hex = true;
            break;
        }
        std::string nibble;
        for (int i = 3; i >= 0; --i) {
            nibble += (val & (1 << i)) ? '1' : '0';
        }
        binary += nibble;
    }
    
    if (invalid_hex) {
        for (int i = 0; i < 12; ++i) {
            info->word_fields[i]->value("Error: Invalid hex character.");
        }
        info->status_output->value("Decoding failed: Invalid hex.");
        return;
    }
    
    if (binary.length() != 132) {
        for (int i = 0; i < 12; ++i) {
            info->word_fields[i]->value("Error: Binary length mismatch.");
        }
        info->status_output->value("Decoding failed: Binary mismatch.");
        return;
    }
    
    // Copy the words into a vector for shuffling
    std::vector<std::string> word_list(words.begin(), words.end());
    
    // Hash the seed word to get a deterministic seed
    size_t hash_seed = std::hash<std::string>{}(seed);
    
    // Set up random number generator with the seed
    std::mt19937 g(hash_seed);
    
    // Shuffle the list deterministically
    std::shuffle(word_list.begin(), word_list.end(), g);
    
    // Extract 12 indices from binary
    std::vector<std::string> output_words;
    bool out_of_bounds = false;
    for (size_t i = 0; i < 132; i += 11) {
        std::string bits = binary.substr(i, 11);
        size_t idx = 0;
        for (char bit : bits) {
            idx = (idx << 1) | (bit - '0');
        }
        if (idx >= word_list.size()) {
            out_of_bounds = true;
            break;
        }
        output_words.push_back(word_list[idx]);
    }
    
    if (out_of_bounds) {
        for (int i = 0; i < 12; ++i) {
            info->word_fields[i]->value("Error: Index out of bounds.");
        }
        info->status_output->value("Decoding failed: Out of bounds.");
        return;
    }
    
    // Set each word in its field
    for (int i = 0; i < 12; ++i) {
        info->word_fields[i]->value(output_words[i].c_str());
    }
    info->status_output->value("Decoding successful.");
}

void clear_cb(Fl_Widget* w, void* param) {
    Info* info = reinterpret_cast<Info*>(param);
    
    info->seed_input->value("");
    info->hex_input->value("");
    for (int i = 0; i < 12; ++i) {
        info->word_fields[i]->value("");
    }
    info->status_output->value("");
}

int main(int argc, char **argv) {
    Fl_Window* window = new Fl_Window(600, 700, "Crypto Wallet CODEC");
    window->resizable(window);  // Make the window resizable
    
    Info info;
    
    int x = 100, y = 10, w = 400, h = 30;
    
    info.seed_input = new Fl_Input(x, y, w, h, "Seed:");
    y += 40;
    
    info.hex_input = new Fl_Input(x, y, w, h, "Hex:");
    y += 40;
    
    for (int i = 0; i < 12; ++i) {
        std::string label = "Word " + std::to_string(i + 1) + ":";
        info.word_fields[i] = new Fl_Input(x, y, w, h);
        info.word_fields[i]->copy_label(label.c_str());
        y += 40;
    }
    
    Fl_Button* encode = new Fl_Button(x, y, 100, h, "Encode");
    Fl_Button* decode = new Fl_Button(x + 120, y, 100, h, "Decode");
    Fl_Button* clear = new Fl_Button(x + 240, y, 100, h, "Clear");
    y += 40;
    
    info.status_output = new Fl_Output(x, y, w, h, "Status:");
    
    window->end();
    
    encode->callback(encode_cb, &info);
    decode->callback(decode_cb, &info);
    clear->callback(clear_cb, &info);
    
    window->show(argc, argv);
    
    return Fl::run();
}
