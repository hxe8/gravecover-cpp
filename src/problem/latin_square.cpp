#include "problem/latin_square.hpp"

#include <fstream>
#include <sstream>
#include <stdexcept>

namespace gravecover::problem {

latin_square::latin_square(int n) : n_(n) {
    if (n_ <= 0) {
        throw std::invalid_argument("latin square order must be positive");
    }
}

int latin_square::cell_col(int r, int c) const noexcept {
    return 1 + (r * n_ + c);
}

int latin_square::row_sym_col(int r, int v) const noexcept {
    return 1 + (n_ * n_) + (r * n_ + (v - 1));
}

int latin_square::col_sym_col(int c, int v) const noexcept {
    return 1 + (2 * n_ * n_) + (c * n_ + (v - 1));
}

std::int32_t latin_square::encode(int r, int c, int v) const noexcept {
    return static_cast<std::int32_t>((r * n_ + c) * n_ + (v - 1));
}

void latin_square::decode(std::int32_t tag, int n, int& r, int& c, int& v) noexcept {
    const int x = static_cast<int>(tag);
    r = x / (n * n);
    c = (x / n) % n;
    v = (x % n) + 1;
}

bool latin_square::sane(const std::vector<std::vector<int>>& grid) const {
    if (static_cast<int>(grid.size()) != n_) {
        return false;
    }

    for (const auto& row : grid) {
        if (static_cast<int>(row.size()) != n_) {
            return false;
        }
    }

    for (int r = 0; r < n_; ++r) {
        std::vector<bool> seen(n_ + 1, false);
        for (int c = 0; c < n_; ++c) {
            const int v = grid[r][c];
            if (v == 0) {
                continue;
            }
            if (v < 0 || v > n_ || seen[v]) {
                return false;
            }
            seen[v] = true;
        }
    }

    for (int c = 0; c < n_; ++c) {
        std::vector<bool> seen(n_ + 1, false);
        for (int r = 0; r < n_; ++r) {
            const int v = grid[r][c];
            if (v == 0) {
                continue;
            }
            if (seen[v]) {
                return false;
            }
            seen[v] = true;
        }
    }

    return true;
}

latin_square_solution latin_square::solve(const std::vector<std::vector<int>>& grid) const {
    if (!sane(grid)) {
        throw std::invalid_argument("invalid partial Latin square");
    }

    gravecover::cover::dlx engine(static_cast<std::size_t>(3 * n_ * n_));

    for (int r = 0; r < n_; ++r) {
        for (int c = 0; c < n_; ++c) {
            if (grid[r][c] != 0) {
                const int v = grid[r][c];
                engine.add_row(
                    {cell_col(r, c), row_sym_col(r, v), col_sym_col(c, v)},
                    encode(r, c, v)
                );
                continue;
            }

            for (int v = 1; v <= n_; ++v) {
                engine.add_row(
                    {cell_col(r, c), row_sym_col(r, v), col_sym_col(c, v)},
                    encode(r, c, v)
                );
            }
        }
    }

    std::vector<std::int32_t> tags;
    latin_square_solution out;
    out.grid.assign(n_, std::vector<int>(n_, 0));
    out.solved = engine.solve_one(tags);
    out.telemetry = engine.telemetry();

    if (!out.solved) {
        return out;
    }

    for (const auto tag : tags) {
        int r = 0;
        int c = 0;
        int v = 0;
        decode(tag, n_, r, c, v);
        out.grid[r][c] = v;
    }

    return out;
}

std::vector<std::vector<int>> latin_square::load_grid(const std::string& path) {
    std::ifstream in(path);
    if (!in) {
        throw std::runtime_error("failed to open grid file: " + path);
    }

    std::vector<std::vector<int>> grid;
    std::string line;

    while (std::getline(in, line)) {
        if (line.empty()) {
            continue;
        }

        std::istringstream iss(line);
        std::vector<int> row;
        int v = 0;
        while (iss >> v) {
            row.push_back(v);
        }
        if (!row.empty()) {
            grid.push_back(std::move(row));
        }
    }

    if (grid.empty()) {
        throw std::runtime_error("grid file is empty");
    }

    return grid;
}

} // namespace gravecover::problem
