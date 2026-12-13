#include "suffix_tree.hpp"

#include <algorithm>
#include <array>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <map>
#include <random>
#include <string>
#include <utility>
#include <vector>

namespace {

class NaiveSuffixTree {
public:
    explicit NaiveSuffixTree(std::string text) : text_(std::move(text)) {
        int end = static_cast<int>(text_.size());
        for (int start = 0; start < end; ++start) {
            insert_suffix(start, end);
        }
    }

private:
    struct Node {
        int start;
        int end;
        std::map<unsigned char, int> children;
    };

    std::string text_;
    std::vector<Node> nodes_{{0, 0, {}}};

    int add_node(int start, int end) {
        nodes_.push_back({start, end, {}});
        return static_cast<int>(nodes_.size()) - 1;
    }

    void insert_suffix(int pos, int end) {
        int parent = 0;

        while (true) {
            unsigned char key = text_[pos];
            auto child_entry = nodes_[parent].children.find(key);

            if (child_entry == nodes_[parent].children.end()) {
                int leaf = add_node(pos, end);
                nodes_[parent].children[key] = leaf;
                return;
            }

            int child = child_entry->second;
            int edge_start = nodes_[child].start;

            int edge_pos = edge_start + 1;
            ++pos;

            while (edge_pos < nodes_[child].end && text_[edge_pos] == text_[pos]) {
                ++edge_pos;
                ++pos;
            }

            if (edge_pos == nodes_[child].end) {
                parent = child;
                continue;
            }

            int split = add_node(edge_start, edge_pos);
            int leaf = add_node(pos, end);

            nodes_[parent].children[key] = split;
            nodes_[child].start = edge_pos;

            nodes_[split].children[text_[edge_pos]] = child;
            nodes_[split].children[text_[pos]] = leaf;

            return;
        }
    }
};

std::string random_string(int length, std::mt19937& generator) {
    constexpr char alphabet[] = "abcdefghijklmnopqrstuvwxyz";
    std::uniform_int_distribution<int> letter(0, 25);
    std::string result(length, 'a');

    for (char& byte : result) {
        byte = alphabet[letter(generator)];
    }

    return result;
}

template <typename Tree>
double construction_ms(std::string text) {
    using Clock = std::chrono::steady_clock;

    const auto start = Clock::now();
    const Tree tree(std::move(text));
    const auto finish = Clock::now();

    return std::chrono::duration<double, std::milli>(finish - start).count();
}

void measure(bool random, std::mt19937& generator) {
    constexpr int repetitions = 7;

    for (int size = 256; size <= 16384; size *= 2) {
        const int half = size / 2;
        std::array<double, repetitions> ukkonen{};
        std::array<double, repetitions> naive{};

        for (int run = 0; run < repetitions; ++run) {
            std::string first = random ? random_string(half, generator)
                                       : std::string(half - 1, 'a') + 'b';
            std::string second = random ? random_string(half, generator)
                                        : std::string(half - 1, 'a') + 'c';
            const std::string text = first + '\0' + second + '\1';

            if (run % 2 == 0) {
                ukkonen[run] = construction_ms<alg::SuffixTree>(text);
                naive[run] = construction_ms<NaiveSuffixTree>(text);
            } else {
                naive[run] = construction_ms<NaiveSuffixTree>(text);
                ukkonen[run] = construction_ms<alg::SuffixTree>(text);
            }
        }

        std::ranges::sort(ukkonen);
        std::ranges::sort(naive);
        std::cout << (random ? "random" : "repeated") << ',' << size << ','
                  << ukkonen[repetitions / 2] << ',' << naive[repetitions / 2] << '\n';
    }
}

} // namespace

int main() {
    std::mt19937 generator(12345);
    std::cout << "dataset,bytes,ukkonen_ms,naive_ms\n" << std::fixed << std::setprecision(6);
    
    measure(true, generator);
    measure(false, generator);
}
