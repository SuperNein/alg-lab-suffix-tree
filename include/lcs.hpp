#pragma once

#include <string>
#include <vector>

namespace alg {

struct LCSResult {
    int length = 0;
    std::vector<std::string> substrings;
};

LCSResult find_lcs(
    const std::string& first,
    const std::string& second
);

} // namespace alg
