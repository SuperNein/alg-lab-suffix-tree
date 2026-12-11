#include "lcs.hpp"
#include "suffix_tree.hpp"

#include <map>
#include <utility>
#include <vector>

namespace alg {

namespace {

constexpr int FIRST = 1;
constexpr int SECOND = 2;
constexpr int BOTH = FIRST | SECOND;

using ChildIterator = std::map<unsigned char, int>::const_iterator;

struct SubtreeInfo {
    int mask = 0;
    int first_pos = -1;
};

struct TraversalFrame {
    int node;
    int depth;
    ChildIterator next_child;

    SubtreeInfo info;
};

struct Matches {
    int length = 0;
    std::vector<int> positions;
};

std::string combine_strings(
    const std::string& first,
    const std::string& second
) {
    std::string text;
    text.reserve(first.size() + second.size() + 2);

    text += first;
    text.push_back('\0');
    text += second;
    text.push_back('\1');

    return text;
}

SubtreeInfo mark_leaf(int depth, int text_size, int split_pos) {
    int suffix_pos = text_size - depth;

    if (suffix_pos < split_pos) {
        return {FIRST, suffix_pos};
    }

    if (suffix_pos > split_pos && suffix_pos < text_size - 1) {
        return {SECOND, -1};
    }

    return {};
}

void merge_info(
    SubtreeInfo& parent,
    const SubtreeInfo& child
) noexcept {
    parent.mask |= child.mask;

    if (parent.first_pos == -1) {
        parent.first_pos = child.first_pos;
    }
}

void consider_match(Matches& matches, const TraversalFrame& frame) {
    if (frame.info.mask != BOTH || frame.depth == 0) {
        return;
    }

    if (frame.depth > matches.length) {
        matches.length = frame.depth;
        matches.positions.clear();
    }

    if (frame.depth == matches.length) {
        matches.positions.push_back(frame.info.first_pos);
    }
}

LCSResult make_result(const SuffixTree& tree, const Matches& matches) {
    LCSResult result;
    result.length = matches.length;
    result.substrings.reserve(matches.positions.size());

    for (int pos : matches.positions) {
        result.substrings.push_back(
            tree.text().substr(pos, matches.length)
        );
    }

    return result;
}

TraversalFrame make_frame(const SuffixTree& tree, int node, int depth) {
    return {
        node,
        depth,
        tree.children(node).begin(),
        {}
    };
}

Matches find_matches(const SuffixTree& tree, int split_pos) {
    Matches matches;
    std::vector<TraversalFrame> stack;

    int text_size = static_cast<int>(tree.text().size());

    stack.push_back(make_frame(tree, tree.root(), 0));

    while (!stack.empty()) {
        TraversalFrame& frame = stack.back();
        const auto& children = tree.children(frame.node);

        // next child
        if (frame.next_child != children.end()) {
            int child = frame.next_child->second;
            int depth = frame.depth + tree.edge_length(child);

            ++frame.next_child;

            stack.push_back(make_frame(tree, child, depth));
            continue;
        }

        // all children processed
        if (children.empty()) {
            frame.info = mark_leaf(frame.depth, text_size, split_pos);
        }

        consider_match(matches, frame);

        SubtreeInfo info = frame.info;
        stack.pop_back();

        if (!stack.empty()) {
            merge_info(stack.back().info, info);
        }
    }

    return matches;
}

} // namespace

LCSResult find_lcs(
    const std::string& first,
    const std::string& second
) {
    SuffixTree tree(combine_strings(first, second));

    Matches matches = find_matches(tree, static_cast<int>(first.size()));

    return make_result(tree, matches);
}

} // namespace alg
