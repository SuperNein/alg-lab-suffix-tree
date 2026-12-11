#include "suffix_tree.hpp"

#include <utility>

namespace alg {

SuffixTree::SuffixTree(std::string text)
    : text_(std::move(text)) {

    create_node(0, 0);

    for (int pos = 0; pos < static_cast<int>(text_.size()); ++pos) {
        extend(pos);
    }
}

int SuffixTree::root() const noexcept {
    return ROOT;
}

const std::string& SuffixTree::text() const noexcept {
    return text_;
}

const std::map<unsigned char, int>& SuffixTree::children(int node) const noexcept {
    return nodes_[node].children;
}

int SuffixTree::edge_length(int node) const noexcept {
    const Node& current = nodes_[node];

    int end = (current.end == OPEN_END)
        ? leaf_end_
        : current.end;

    return end - current.start;
}

int SuffixTree::create_node(int start, int end) {
    Node node;
    node.start = start;
    node.end = end;

    nodes_.push_back(std::move(node));

    return static_cast<int>(nodes_.size()) - 1;
}

void SuffixTree::add_leaf(int parent, int pos) {
    int leaf = create_node(pos, OPEN_END);
    nodes_[parent].children[text_[pos]] = leaf;
}

int SuffixTree::split_edge(int parent, int child, int offset) {
    int start = nodes_[child].start;
    int split = create_node(start, start + offset);

    nodes_[parent].children[text_[start]] = split;

    nodes_[child].start += offset;
    nodes_[split].children[text_[start + offset]] = child;

    return split;
}

bool SuffixTree::walk_down(int node) noexcept {
    int length = edge_length(node);

    if (active_.length < length) {
        return false;
    }

    active_.edge += length;
    active_.length -= length;
    active_.node = node;

    return true;
}

void SuffixTree::next_suffix(int pos) noexcept {
    --remainder_;

    if (active_.node == ROOT && active_.length > 0) {
        --active_.length;
        active_.edge = pos - remainder_ + 1;
    } else if (active_.node != ROOT) {
        active_.node = nodes_[active_.node].suffix_link;
    }
}

SuffixTree::ExtensionSite SuffixTree::prepare_extension(int pos) {
    while (true) {
        if (active_.length == 0) {
            active_.edge = pos;
        }

        unsigned char symbol = text_[active_.edge];
        auto it = nodes_[active_.node].children.find(symbol);

        if (it == nodes_[active_.node].children.end()) {
            return {ExtensionKind::missing_edge, active_.node};
        }

        int next = it->second;

        if (walk_down(next)) {
            continue;
        }

        if (text_[nodes_[next].start + active_.length] == text_[pos]) {
            return {ExtensionKind::existing_path, active_.node};
        }

        int split = split_edge(active_.node, next, active_.length);

        return {ExtensionKind::split_edge, split};
    }
}

void SuffixTree::extend(int pos) {
    // extend all leaves
    leaf_end_ = pos + 1;
    ++remainder_;

    int pending_link = -1;

    while (remainder_ > 0) {
        ExtensionSite site = prepare_extension(pos);

        if (pending_link != -1) {
            nodes_[pending_link].suffix_link = site.parent;
        }

        // stop current phase
        if (site.kind == ExtensionKind::existing_path) {
            ++active_.length;
            break;
        }

        // add new leaf
        add_leaf(site.parent, pos);

        pending_link = (site.kind == ExtensionKind::split_edge)
            ? site.parent
            : -1;

        next_suffix(pos);
    }
}

} // namespace alg
