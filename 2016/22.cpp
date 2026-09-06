/*
 * Problem 22, Advent of Code 2016
 * Danjel McGougan
 */

#include <algorithm>
#include <array>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <functional>
#include <iostream>
#include <print>
#include <queue>
#include <source_location>
#include <string>
#include <unordered_set>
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

struct array_hash_t
{
    template <class T, size_t N>
    size_t operator()(const array<T, N>& a) const noexcept
    {
        size_t h = 0;
        for (const auto& x : a) {
            h ^= hash<T>{}(x) + 0x9e3779b97f4a7c15ull + (h << 6) + (h >> 2);
        }
        return h;
    }
};

int main(int argc, char* argv[])
{
    // Get input stream
    ifstream file;
    istream& in = (argc > 1 ? (file.open(argv[1]), file) : cin);
    CHECK(in);

    // Parse input
    vector<array<int, 4>> nodes;
    {
        string line;
        CHECK(getline(in, line));
        CHECK(getline(in, line));
        while (getline(in, line)) {
            auto& [x, y, size, used] = nodes.emplace_back();
            CHECK(sscanf(line.c_str(), "/dev/grid/node-x%d-y%d %dT %dT", &x, &y, &size, &used) ==
                  4);
            CHECK(size >= 0 && used >= 0 && size >= used);
            CHECK(x >= 0 && y >= 0);
        }
    }
    int nsize = nodes.size();

    // Solve part 1
    int part1 = 0;
    {
        for (int i = 0; i < nsize; ++i) {
            for (int j = 0; j < nsize; ++j) {
                if (i == j) continue;
                part1 += (nodes[i][3] && nodes[i][3] <= nodes[j][2] - nodes[j][3]);
            }
        }
    }

    // Solve part 2
    int part2 = -1;
    {
        // Find size of grid and find the empty node
        int xsize = 0;
        int ysize = 0;
        int xempty = -1;
        int yempty = -1;
        int empty_size = -1;
        for (const auto& [x, y, size, used] : nodes) {
            xsize = max(xsize, x + 1);
            ysize = max(ysize, y + 1);
            if (used == 0) {
                // Assume there is exactly one empty node
                CHECK(xempty < 0);
                xempty = x;
                yempty = y;
                empty_size = size;
            }
        }
        CHECK(xsize * ysize == nodes.size());
        CHECK(xempty >= 0);

        // Generate the grid
        vector<string> grid(ysize, string(xsize, 0));
        for (const auto& [x, y, size, used] : nodes) {
            char c = '.';
            if (x == xsize - 1 && y == 0) {
                CHECK(used <= empty_size);
            } else if (used > empty_size) {
                c = '#';
            }
            CHECK(!grid[y][x]);
            grid[y][x] = c;
        }

        // BFS
        unordered_set<array<int, 4>, array_hash_t> seen;
        queue<array<int, 5>> q;
        seen.insert({xsize - 1, 0, xempty, yempty});
        q.push({0, xsize - 1, 0, xempty, yempty});
        while (!q.empty()) {
            auto [steps, xd, yd, xe, ye] = q.front();
            q.pop();
            // Check if the data is in the goal position
            if (xd == 0 && yd == 0) {
                part2 = steps;
                break;
            }
            // Move empty node
            constexpr int dir[4][2] = {{-1, 0}, {0, 1}, {1, 0}, {0, -1}};
            for (const auto& [dx, dy] : dir) {
                int nxe = xe + dx;
                int nye = ye + dy;
                if (nxe < 0 || nxe >= xsize || nye < 0 || nye >= ysize) continue;
                if (grid[nye][nxe] == '#') continue;
                // Check if the data is also moving
                bool move_data = (nxe == xd && nye == yd);
                int nxd = move_data ? xe : xd;
                int nyd = move_data ? ye : yd;
                // Push if new state has not been seen before
                if (seen.insert({nxd, nyd, nxe, nye}).second) {
                    q.push({steps + 1, nxd, nyd, nxe, nye});
                }
            }
        }
        CHECK(part2 >= 0);
    }

    // Output answers
    println("Part 1: {}", part1);
    println("Part 2: {}", part2);

    return 0;
}
