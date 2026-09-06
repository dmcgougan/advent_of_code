/*
 * Problem 1, Advent of Code 2016
 * Danjel McGougan
 */

#include <cstdlib>
#include <fstream>
#include <iostream>
#include <print>
#include <set>
#include <source_location>
#include <sstream>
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
    vector<pair<char, int>> directions;
    {
        string line;
        CHECK(getline(in, line));
        stringstream ss(line);
        while (ss) {
            auto& [turn, walk] = directions.emplace_back();
            CHECK(ss >> turn);
            CHECK(ss >> walk);
            ss.ignore(2);
        }
    }

    // Common
    constexpr int dir[4][2] = {{-1, 0}, {0, 1}, {1, 0}, {0, -1}};

    // Solve part 1
    int part1;
    {
        int row = 0;
        int col = 0;
        int d = 0;
        for (const auto& [turn, walk] : directions) {
            d = (d + (turn == 'R' ? 1 : -1)) & 3;
            auto [dr, dc] = dir[d];
            row += walk * dr;
            col += walk * dc;
        }
        part1 = abs(row) + abs(col);
    }

    // Solve part 2
    int part2 = 0;
    {
        int row = 0;
        int col = 0;
        int d = 0;
        set<pair<int, int>> seen;
        seen.insert({row, col});
        for (const auto& [turn, walk] : directions) {
            d = (d + (turn == 'R' ? 1 : -1)) & 3;
            auto [dr, dc] = dir[d];
            bool found = false;
            for (int i = 0; i < walk; ++i) {
                row += dr;
                col += dc;
                if (seen.contains({row, col})) {
                    found = true;
                    break;
                }
                seen.insert({row, col});
            }
            if (found) break;
        }
        part2 = abs(row) + abs(col);
    }

    // Output answers
    println("Part 1: {}", part1);
    println("Part 2: {}", part2);

    return 0;
}
