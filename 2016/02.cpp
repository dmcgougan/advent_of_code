/*
 * Problem 2, Advent of Code 2016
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
    vector<string> codes;
    for (string line; getline(in, line);) {
        codes.emplace_back(std::move(line));
    }

    // Common
    auto solve = [&](const vector<string>& grid, int row, int col) {
        int rows = grid.size();
        int cols = grid[0].size();
        string result;
        for (const string& code : codes) {
            for (char c : code) {
                static const string dir_c = "URDL";
                size_t d = dir_c.find(c);
                CHECK(d != string::npos);
                constexpr int dir[4][2] = {{-1, 0}, {0, 1}, {1, 0}, {0, -1}};
                auto [dr, dc] = dir[d];
                int nr = row + dr;
                int nc = col + dc;
                if (nr < 0 || nr >= rows || nc < 0 || nc >= cols || grid[nr][nc] == ' ') continue;
                row = nr;
                col = nc;
            }
            result += grid[row][col];
        }
        return result;
    };

    // Solve part 1
    string part1 = solve({"123", "456", "789"}, 1, 1);

    // Solve part 2
    string part2 = solve({"  1  ", " 234 ", "56789", " ABC ", "  D  "}, 2, 0);

    // Output answers
    println("Part 1: {}", part1);
    println("Part 2: {}", part2);

    return 0;
}
