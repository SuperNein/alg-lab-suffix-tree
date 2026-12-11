#include "lcs.hpp"

#include <iostream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string first;
    std::string second;

    std::getline(std::cin, first);
    std::getline(std::cin, second);

    const auto result = alg::find_lcs(first, second);

    std::cout << result.length << '\n';

    for (const auto& substring : result.substrings) {
        std::cout << substring << '\n';
    }

    return 0;
}
