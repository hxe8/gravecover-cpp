#include "problem/latin_square.hpp"
#include "util/args.hpp"

#include <chrono>
#include <cstdlib>
#include <iostream>

namespace {

void print_grid(const std::vector<std::vector<int>>& grid) {
    for (const auto& row : grid) {
        for (std::size_t i = 0; i < row.size(); ++i) {
            std::cout << row[i];
            if (i + 1 != row.size()) {
                std::cout << ' ';
            }
        }
        std::cout << '\n';
    }
}

void usage() {
    std::cout
        << "gravecover\n"
        << "usage:\n"
        << "  gravecover --size <n> --grid <path>\n";
}

} // namespace

int main(int argc, char** argv) {
    try {
        if (argc <= 1) {
            usage();
            return EXIT_FAILURE;
        }

        const gravecover::util::args av(argc, argv);
        const int n = std::stoi(av.get("size"));
        const auto grid_path = av.get("grid");

        const auto grid = gravecover::problem::latin_square::load_grid(grid_path);
        gravecover::problem::latin_square solver(n);

        const auto t0 = std::chrono::steady_clock::now();
        const auto res = solver.solve(grid);
        const auto t1 = std::chrono::steady_clock::now();

        if (!res.solved) {
            std::cout << "no solution\n";
            return EXIT_SUCCESS;
        }

        print_grid(res.grid);

        const auto elapsed =
            std::chrono::duration_cast<std::chrono::microseconds>(t1 - t0).count();

        std::cout << "\n"
                  << "node_visits: " << res.telemetry.node_visits << "\n"
                  << "branches:    " << res.telemetry.branch_count << "\n"
                  << "solutions:   " << res.telemetry.solutions << "\n"
                  << "elapsed_us:  " << elapsed << "\n";

        return EXIT_SUCCESS;
    } catch (const std::exception& e) {
        std::cerr << "gravecover: " << e.what() << '\n';
        return EXIT_FAILURE;
    }
}
