#pragma once

#include "cover/dlx.hpp"

#include <cstdint>
#include <string>
#include <vector>

namespace gravecover::problem {

struct latin_square_solution {
    bool solved = false;
    std::vector<std::vector<int>> grid;
    gravecover::cover::stats telemetry;
};

class latin_square {
public:
    explicit latin_square(int n);

    [[nodiscard]] latin_square_solution solve(const std::vector<std::vector<int>>& grid) const;
    [[nodiscard]] static std::vector<std::vector<int>> load_grid(const std::string& path);

private:
    int n_;

    [[nodiscard]] int cell_col(int r, int c) const noexcept;
    [[nodiscard]] int row_sym_col(int r, int v) const noexcept;
    [[nodiscard]] int col_sym_col(int c, int v) const noexcept;
    [[nodiscard]] std::int32_t encode(int r, int c, int v) const noexcept;
    [[nodiscard]] static void decode(std::int32_t tag, int n, int& r, int& c, int& v) noexcept;
    [[nodiscard]] bool sane(const std::vector<std::vector<int>>& grid) const;
};

} // namespace gravecover::problem
