/*
 * Problem 6, Advent of Code 2026
 * Danjel McGougan
 */

#include <cstdlib>
#include <fstream>
#include <iostream>
#include <print>
#include <queue>
#include <source_location>
#include <string>
#include <unordered_map>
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

template <typename T = int>
static vector<T> ints(string_view s)
{
    vector<T> ret;
    const char* p = s.data();
    const char* end = s.data() + s.size();
    while (p < end) {
        bool digit = *p >= '0' && *p <= '9';
        bool neg = *p == '-' && p + 1 < end && p[1] >= '0' && p[1] <= '9' &&
            (p == s.data() || p[-1] < '0' || p[-1] > '9');
        if (!digit && !neg) {
            ++p;
            continue;
        }
        T value;
        auto [ptr, ec] = from_chars(p, end, value);
        CHECK(ec == errc{});
        ret.push_back(value);
        p = ptr;
    }
    return ret;
}

int main(int argc, char* argv[])
{
    // Get input stream
    ifstream file;
    istream& in = (argc > 1 ? (file.open(argv[1]), file) : cin);
    CHECK(in);

    // Parse input
    unordered_map<int, unordered_set<int>> adj;
    unordered_set<int> ids;
    for (string line; getline(in, line);) {
        vector<int> nums = ints(line);
        CHECK(nums.size() >= 2);
        int id0 = nums[0];
        ids.insert(id0);
        for (auto iter = nums.begin() + 1; iter != nums.end(); ++iter) {
            int id1 = *iter;
            adj[id0].insert(id1);
            adj[id1].insert(id0);
            ids.insert(id1);
        }
    }
    int num_ids = ids.size();

    // Find shortest distance to all nodes from a specific node
    auto bfs = [&](int id) {
        unordered_map<int, array<int, 2>> info;
        queue<int> q;
        info[id] = {0, -1};
        q.push(id);
        while (!q.empty()) {
            id = q.front();
            q.pop();
            int d = info[id][0];
            for (int nid : adj[id]) {
                if (info.try_emplace(nid, array<int, 2>{d + 1, id}).second) q.push(nid);
            }
        }
        return info;
    };

    // Find the 4 corners
    vector<int> corners;
    for (int id : ids) {
        if (adj[id].size() == 2) corners.push_back(id);
    }
    CHECK(corners.size() == 4);

    // Find side length and assume it is a square
    int side;
    for (side = 1; side * side < num_ids; ++side);
    CHECK(side * side == num_ids);

    // Choose the first corner and find the two corners it shares a perimeter with
    vector<vector<int>> grid(side, vector<int>(side, -1));  // (row, col) -> id
    unordered_map<int, array<int, 2>> pos;                  // id -> (row, col)
    {
        int dr = 0;
        int dc = 1;
        int c0 = corners[0];
        grid[0][0] = c0;
        pos[c0] = {0, 0};
        auto info = bfs(c0);
        for (int c : corners) {
            if (info[c][0] + 1 != side) continue;
            // Found a perimeter from c0 to c; assign coordinates
            int row = dr * (side - 1);
            int col = dc * (side - 1);
            while (row || col) {
                grid[row][col] = c;
                pos[c] = {row, col};
                row -= dr;
                col -= dc;
                c = info[c][1];  // shortest path back to c0
            }
            CHECK(c == c0);
            swap(dr, dc);
        }
    }

    // Find a common adjacent id between id0 and id1 that is not id
    auto common_adj = [&](int id0, int id1, int id) {
        for (int a : adj[id0])
            if (a != id && adj[id1].contains(a)) return a;
        return -1;
    };

    // We have the top and left perimeters of the square done
    // Fill the interior
    for (int r = 1; r < side; ++r) {
        for (int c = 1; c < side; ++c) {
            // Find what is adjacent to both (r-1, c) and (r, c-1) and is not (r-1, c-1)
            int id = common_adj(grid[r - 1][c], grid[r][c - 1], grid[r - 1][c - 1]);
            CHECK(id >= 0);
            grid[r][c] = id;
            pos[id] = {r, c};
        }
    }

    // Make sure we have the nodes needed
    CHECK(pos.find(1) != pos.end());
    CHECK(pos.find(2) != pos.end());
    CHECK(pos.find(3) != pos.end());
    CHECK(pos.find(2026) != pos.end());

    // Solve part 1
    int part1 = grid[side / 2][side / 2];

    // Solve part 2
    // Try all flip/rotations and see which fits
    string part2;
    auto d4 = [](array<int, 2> p, int t) {
        if (t & 1) swap(p[0], p[1]);
        if (t & 2) p[0] = -p[0];
        if (t & 4) p[1] = -p[1];
        return p;
    };
    for (int t = 0; t < 8; ++t) {
        // Determine translation from ID 1
        array<int, 2> p = d4(pos[1], t);
        int dr = 47 - p[0];
        int dc = 30 - p[1];
        // Check if ID 2 is at the correct position
        p = d4(pos[2], t);
        if (p[0] + dr != 29 || p[1] + dc != 59) continue;
        // Check if ID 3 is at the correct position
        p = d4(pos[3], t);
        if (p[0] + dr != 56 || p[1] + dc != 35) continue;
        // Yes, find ID 2026 in this coordinate system
        p = d4(pos[2026], t);
        part2 = format("{},{}", p[0] + dr, p[1] + dc);
        break;
    }
    CHECK(!part2.empty());

    // Output answers
    println("Part 1: {}", part1);
    println("Part 2: {}", part2);

    return 0;
}
