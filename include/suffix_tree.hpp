#pragma once

#include <map>
#include <string>
#include <vector>

namespace alg {

class SuffixTree {
public:
    explicit SuffixTree(std::string text);

    int root() const noexcept;
    int edge_length(int node) const noexcept;
    const std::map<unsigned char, int>& children(int node) const noexcept;
    const std::string& text() const noexcept;

private:
    static constexpr int ROOT = 0;
    static constexpr int OPEN_END = -1;

    struct Node {
        int start = 0;
        int end = 0;

        std::map<unsigned char, int> children;
        int suffix_link = ROOT;
    };

    struct ActivePoint {
        int node = ROOT;
        int edge = -1;
        int length = 0;
    };

    enum class ExtensionKind {
        existing_path,
        missing_edge,
        split_edge
    };

    struct ExtensionSite {
        ExtensionKind kind;
        int parent;
    };

    std::string text_;
    std::vector<Node> nodes_;

    ActivePoint active_;
    int leaf_end_ = 0;
    int remainder_ = 0;

    int create_node(int start, int end);
    void add_leaf(int parent, int pos);
    int split_edge(int parent, int child, int offset);

    bool walk_down(int node) noexcept;
    void next_suffix(int pos) noexcept;

    ExtensionSite prepare_extension(int pos);
    void extend(int pos);
};

} // namespace alg
