/*
 * Problem 3, Advent of Code 2026
 * Danjel McGougan
 */

#include <cstdlib>
#include <fstream>
#include <iostream>
#include <print>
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
    for (string line; getline(in, line);) {
        CHECK(grid.empty() || line.size() == grid[0].size());
        grid.emplace_back(std::move(line));
    }
    CHECK(!grid.empty() && !grid[0].empty());
    int rows = grid.size();
    int cols = grid[0].size();
    auto inside = [&](int r, int c) { return r >= 0 && r < rows && c >= 0 && c < cols; };
    auto tree = [&](int r, int c) { return inside(r, c) && grid[r][c] == '#'; };

    // Solve part 1
    int part1 = 0;
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            if (!tree(r, c)) continue;
            for (int s = 1; inside(r + s, c + s); ++s) {
                part1 += tree(r + s, c) && tree(r, c + s) && tree(r + s, c + s);
            }
        }
    }

    // Solve part 2
    int part2 = 0;
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            if (!tree(r, c)) continue;
            for (int s = 1; r + s < rows; ++s) {
                for (int rot = 0; rot < s; ++rot) {
                    int s0 = s - rot;
                    int s1 = rot;
                    if (!tree(r + s1, c + s0)) continue;
                    if (!tree(r + s0, c - s1)) continue;
                    if (!tree(r + s0 + s1, c + s0 - s1)) continue;
                    ++part2;
                }
            }
        }
    }

    // Output answers
    println("Part 1: {}", part1);
    println("Part 2: {}", part2);

    return 0;
}
