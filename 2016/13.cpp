/*
 * Problem 13, Advent of Code 2016
 * Danjel McGougan
 */

#include <array>
#include <bit>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <print>
#include <queue>
#include <set>
#include <source_location>
#include <utility>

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
    int fav_num;
    CHECK(in >> fav_num);

    // Common
    auto bfs = [&](int max_steps = -1) -> int {
        auto is_open = [&](int x, int y) {
            return !(popcount(unsigned(x * x + 3 * x + 2 * x * y + y + y * y + fav_num)) & 1);
        };
        set<array<int, 2>> seen;
        queue<array<int, 3>> q;
        seen.insert({1, 1});
        q.push({0, 1, 1});
        while (!q.empty()) {
            auto [moves, x, y] = q.front();
            q.pop();
            if (max_steps < 0) {
                if (x == 31 && y == 39) {
                    return moves;
                }
            } else if (moves == max_steps) {
                return seen.size();
            }
            constexpr int dir[4][2] = {{-1, 0}, {0, 1}, {1, 0}, {0, -1}};
            for (const auto& [dx, dy] : dir) {
                int nx = x + dx;
                int ny = y + dy;
                if (nx >= 0 && ny >= 0 && is_open(nx, ny) && seen.insert({nx, ny}).second) {
                    q.push({moves + 1, nx, ny});
                }
            }
        }
        CHECK(false);
        unreachable();
    };

    // Solve part 1
    int part1 = bfs();

    // Solve part 2
    int part2 = bfs(50);

    // Output answers
    println("Part 1: {}", part1);
    println("Part 2: {}", part2);

    return 0;
}
