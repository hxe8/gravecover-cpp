#include "problem/latin_square.hpp"

#include <cstdlib>
#include <iostream>
#include <vector>

int main() {
    gravecover::problem::latin_square solver(4);

    const std::vector<std::vector<int>> grid{
        {1, 0, 0, 4},
        {0, 4, 1, 0},
        {0, 1, 4, 0},
        {4, 0, 0, 1},
    };

    const auto res = solver.solve(grid);
    if (!res.solved) {
        std::cerr << "expected solution\n";
        return EXIT_FAILURE;
    }

    const std::vector<std::vector<int>> want{
        {1, 2, 3, 4},
        {3, 4, 1, 2},
        {2, 1, 4, 3},
        {4, 3, 2, 1},
    };

    if (res.grid != want) {
        std::cerr << "wrong solution\n";
        return EXIT_FAILURE;
    }

    std::cout << "ok\n";
    return EXIT_SUCCESS;
}
