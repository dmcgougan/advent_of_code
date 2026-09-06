/*
 * Problem 24, Advent of Code 2016
 * Danjel McGougan
 */

#include <array>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <print>
#include <queue>
#include <source_location>
#include <string>
#include <vector>

using namespace std;

[[noreturn]] static void check_failed(unsigned line)
{
    println("CHECK failed at line {}", line);
    exit(1);
}

template <typename T>
static inline void CHECK(T&& ok, unsigned line = source_location::current().line())
{
    if (!static_cast<bool>(ok)) [[unlikely]] {
        check_failed(line);
    }
}

int main(int argc, char* argv[])
{
    // Get input stream
    ifstream file;
    istream& in = (argc > 1 ? (file.open(argv[1]), file) : cin);
    CHECK(in);

    // Parse input
    vector<string> grid;
    int all_locations = 0;
    int start_row = -1;
    int start_col = -1;
    {
        int row = 0;
        for (string line; getline(in, line); ++row) {
            CHECK(grid.empty() || line.size() == grid[0].size());
            int lsize = line.size();
            for (int col = 0; col < lsize; ++col) {
                char tile = line[col];
                if (tile >= '0' && tile <= '9') {
                    if (tile == '0') {
                        start_row = row;
                        start_col = col;
                    } else {
                        all_locations |= (1 << (tile - '1'));
                    }
                }
            }
            grid.emplace_back(std::move(line));
        }
        CHECK(!grid.empty() && all_locations && start_row >= 0);
    }
    int rows = grid.size();
    int cols = grid[0].size();

    // Common
    auto bfs = [&](bool go_back = false) {
        int result = -1;
        vector<bool> seen((1 << 9) * rows * cols, false);
        queue<array<int, 4>> q;
        seen[start_row * cols + start_col] = true;
        q.push({0, start_row, start_col, 0});
        while (!q.empty()) {
            auto [steps, row, col, found_locations] = q.front();
            q.pop();
            if (found_locations == all_locations &&
                (!go_back || (row == start_row && col == start_col)))
            {
                result = steps;
                break;
            }
            constexpr int dir[4][2] = {{-1, 0}, {0, 1}, {1, 0}, {0, -1}};
            for (const auto& [dr, dc] : dir) {
                int nr = row + dr;
                int nc = col + dc;
                if (nr < 0 || nr >= rows || nc < 0 || nc >= cols) continue;
                char tile = grid[nr][nc];
                if (tile == '#') continue;
                int nfl = found_locations;
                if (tile >= '1' && tile <= '9') {
                    // Found a location
                    nfl |= (1 << (tile - '1'));
                }
                int idx = nfl * rows * cols + nr * cols + nc;
                if (!seen[idx]) {
                    seen[idx] = true;
                    q.push({steps + 1, nr, nc, nfl});
                }
            }
        }
        CHECK(result >= 0);
        return result;
    };

    // Solve part 1
    int part1 = bfs();

    // Solve part 2
    int part2 = bfs(true);

    // Output answers
    println("Part 1: {}", part1);
    println("Part 2: {}", part2);

    return 0;
}
