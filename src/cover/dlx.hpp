#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

namespace gravecover::cover {

struct placement {
    std::vector<int> cols;
    std::int32_t tag = -1;
};

struct stats {
    std::uint64_t node_visits = 0;
    std::uint64_t branch_count = 0;
    std::uint64_t solutions = 0;
};

class dlx {
public:
    explicit dlx(std::size_t column_count);

    void add_row(std::vector<int> cols, std::int32_t tag);
    bool solve_one(std::vector<std::int32_t>& out_tags);
    [[nodiscard]] const stats& telemetry() const noexcept;

private:
    struct node {
        int l = 0;
        int r = 0;
        int u = 0;
        int d = 0;
        int c = 0;
        std::int32_t tag = -1;
    };

    std::vector<node> ns_;
    std::vector<int> sz_;
    std::vector<int> row_anchor_;
    std::vector<std::int32_t> cur_;
    stats st_{};

    void link_h(std::vector<int>& row_nodes);
    void cover_col(int c);
    void uncover_col(int c);
    int choose_col() const;
    bool search(std::vector<std::int32_t>& out_tags, int depth);
};

} // namespace gravecover::cover
