#include "cover/dlx.hpp"

#include <algorithm>
#include <limits>
#include <stdexcept>

namespace gravecover::cover {

dlx::dlx(std::size_t column_count)
    : ns_(column_count + 1), sz_(column_count + 1, 0), row_anchor_{} {
    const auto n = static_cast<int>(column_count);
    for (int i = 0; i <= n; ++i) {
        ns_[i].l = (i == 0) ? n : i - 1;
        ns_[i].r = (i == n) ? 0 : i + 1;
        ns_[i].u = i;
        ns_[i].d = i;
        ns_[i].c = i;
    }
}

void dlx::link_h(std::vector<int>& row_nodes) {
    const auto k = static_cast<int>(row_nodes.size());
    for (int i = 0; i < k; ++i) {
        const int a = row_nodes[i];
        const int b = row_nodes[(i + 1) % k];
        const int p = row_nodes[(i - 1 + k) % k];
        ns_[a].r = b;
        ns_[a].l = p;
    }
}

void dlx::add_row(std::vector<int> cols, std::int32_t tag) {
    if (cols.empty()) {
        throw std::invalid_argument("dlx row must contain at least one column");
    }

    std::sort(cols.begin(), cols.end());
    cols.erase(std::unique(cols.begin(), cols.end()), cols.end());

    std::vector<int> row_nodes;
    row_nodes.reserve(cols.size());

    for (const int col : cols) {
        if (col <= 0 || static_cast<std::size_t>(col) >= ns_.size()) {
            throw std::out_of_range("dlx column index out of range");
        }

        const int idx = static_cast<int>(ns_.size());
        ns_.push_back({});
        ns_[idx].c = col;
        ns_[idx].tag = tag;

        ns_[idx].d = col;
        ns_[idx].u = ns_[col].u;
        ns_[ns_[col].u].d = idx;
        ns_[col].u = idx;

        ++sz_[col];
        row_nodes.push_back(idx);
    }

    link_h(row_nodes);
    row_anchor_.push_back(row_nodes.front());
}

void dlx::cover_col(int c) {
    ns_[ns_[c].r].l = ns_[c].l;
    ns_[ns_[c].l].r = ns_[c].r;

    for (int i = ns_[c].d; i != c; i = ns_[i].d) {
        for (int j = ns_[i].r; j != i; j = ns_[j].r) {
            ns_[ns_[j].d].u = ns_[j].u;
            ns_[ns_[j].u].d = ns_[j].d;
            --sz_[ns_[j].c];
        }
    }
}

void dlx::uncover_col(int c) {
    for (int i = ns_[c].u; i != c; i = ns_[i].u) {
        for (int j = ns_[i].l; j != i; j = ns_[j].l) {
            ++sz_[ns_[j].c];
            ns_[ns_[j].d].u = j;
            ns_[ns_[j].u].d = j;
        }
    }

    ns_[ns_[c].r].l = c;
    ns_[ns_[c].l].r = c;
}

int dlx::choose_col() const {
    int best = ns_[0].r;
    int best_sz = std::numeric_limits<int>::max();

    for (int c = ns_[0].r; c != 0; c = ns_[c].r) {
        if (sz_[c] < best_sz) {
            best_sz = sz_[c];
            best = c;
            if (best_sz <= 1) {
                break;
            }
        }
    }
    return best;
}

bool dlx::search(std::vector<std::int32_t>& out_tags, int depth) {
    ++st_.node_visits;

    if (ns_[0].r == 0) {
        ++st_.solutions;
        out_tags = cur_;
        return true;
    }

    const int c = choose_col();
    if (c == 0 || sz_[c] == 0) {
        return false;
    }

    cover_col(c);

    for (int r = ns_[c].d; r != c; r = ns_[r].d) {
        ++st_.branch_count;

        if (static_cast<int>(cur_.size()) <= depth) {
            cur_.push_back(ns_[r].tag);
        } else {
            cur_[depth] = ns_[r].tag;
        }

        for (int j = ns_[r].r; j != r; j = ns_[j].r) {
            cover_col(ns_[j].c);
        }

        if (search(out_tags, depth + 1)) {
            uncover_col(c);
            return true;
        }

        for (int j = ns_[r].l; j != r; j = ns_[j].l) {
            uncover_col(ns_[j].c);
        }
    }

    uncover_col(c);
    return false;
}

bool dlx::solve_one(std::vector<std::int32_t>& out_tags) {
    out_tags.clear();
    cur_.clear();
    st_ = {};
    return search(out_tags, 0);
}

const stats& dlx::telemetry() const noexcept {
    return st_;
}

} // namespace gravecover::cover
