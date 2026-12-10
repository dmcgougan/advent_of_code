/*
 * Problem 10, Advent of Code 2026
 * Danjel McGougan
 */

#include <algorithm>
#include <array>
#include <climits>
#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <functional>
#include <iostream>
#include <print>
#include <queue>
#include <source_location>
#include <string>
#include <tuple>
#include <unordered_map>
#include <utility>
#include <vector>

using namespace std;
using ll = long long;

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

    // Types
    static constexpr int MAX_ROBOTS = 12;
    struct maze_t
    {
        vector<string> grid;
        int rows{};
        int cols{};
        vector<vector<int>> dist;
        vector<array<int, 2>> robot;
        vector<array<int, 2>> shelter;
        bool inside(int r, int c) const { return r >= 0 && r < rows && c >= 0 && c < cols; };
    };
    static constexpr int dir4[4][2] = {{-1, 0}, {0, 1}, {1, 0}, {0, -1}};

    // Parse input
    vector<maze_t> mazes;
    for (;;) {
        maze_t m;
        for (string line; getline(in, line) && !line.empty();) {
            CHECK(m.grid.empty() || line.size() == m.grid[0].size());
            m.grid.emplace_back(std::move(line));
        }
        if (m.grid.empty()) break;
        CHECK(!m.grid[0].empty());
        m.rows = m.grid.size();
        m.cols = m.grid[0].size();
        m.dist = vector<vector<int>>(m.rows, vector<int>(m.cols, -1));
        for (int r = 0; r < m.rows; ++r) {
            for (int c = 0; c < m.cols; ++c) {
                if (m.grid[r][c] == '@') m.robot.push_back({r, c});
                if (m.grid[r][c] == 'S') m.shelter.push_back({r, c});
            }
        }
        CHECK(m.rows < 256 && m.cols < 256 && m.robot.size() <= MAX_ROBOTS);
        mazes.emplace_back(std::move(m));
    }

    // Solve part 1
    ll part1;
    {
        auto bfs = [&](maze_t& m, int sr, int sc) {
            int dist = -1;
            queue<array<int, 2>> q;
            m.dist[sr][sc] = 0;
            q.push({sr, sc});
            while (!q.empty()) {
                auto [r, c] = q.front();
                q.pop();
                if (m.grid[r][c] == '@') dist = m.dist[r][c];
                for (const auto& [dr, dc] : dir4) {
                    int nr = r + dr;
                    int nc = c + dc;
                    if (!m.inside(nr, nc) || m.grid[nr][nc] == '#') continue;
                    int& d = m.dist[nr][nc];
                    if (d >= 0) continue;
                    d = m.dist[r][c] + 1;
                    q.push({nr, nc});
                }
            }
            CHECK(dist >= 0);
            return dist;
        };
        part1 = 1;
        for (maze_t& m : mazes) {
            int steps = 0;
            // Search from shelter to starting position to make the data work for part 2
            // For part 1 either direction gives the same answer
            for (auto [sr, sc] : m.shelter) {
                steps += bfs(m, sr, sc);
            }
            part1 *= steps;
        }
    }

    // Solve part 2
    ll part2;
    {
        using state_t = array<uint8_t, 2 * MAX_ROBOTS>;
        // Largest shortest distance to shelter (distance calculated in part 1)
        auto h = [](const maze_t& m, const state_t& s) {
            int robots = m.robot.size();
            int max_dist = 0;
            for (int rbt = 0; rbt < robots; ++rbt) {
                max_dist = max(max_dist, m.dist[s[2 * rbt]][s[2 * rbt + 1]]);
            }
            return max_dist;
        };
        auto a_star = [&](const maze_t& m) {
            int robots = m.robot.size();
            unordered_map<state_t, int, array_hash_t> best;
            using entry_t = tuple<int, int, state_t>;  // <g + h, g, state>
            auto cmp = [](const entry_t& a, const entry_t& b) {
                return get<0>(a) > get<0>(b);  // smaller g + h first
            };
            priority_queue<entry_t, vector<entry_t>, decltype(cmp)> q(cmp);
            // Compute start state
            state_t s{};
            for (int rbt = 0; rbt < robots; ++rbt) {
                s[2 * rbt] = m.robot[rbt][0];
                s[2 * rbt + 1] = m.robot[rbt][1];
            }
            best.emplace(s, 0);
            q.push({h(m, s), 0, s});
            while (!q.empty()) {
                auto [f, g, s] = q.top();
                q.pop();
                // Check if we reached the goal state
                if (f == g) return g;
                // Check if we have already found a better way to reach this state
                if (best.at(s) < g) continue;
                for (const auto& [dr, dc] : dir4) {
                    // Calculate the new state after this move
                    state_t ns = s;
                    for (int rbt = 0; rbt < robots; ++rbt) {
                        int nr = ns[2 * rbt] + dr;
                        int nc = ns[2 * rbt + 1] + dc;
                        if (m.inside(nr, nc) && m.grid[nr][nc] != '#') {
                            ns[2 * rbt] = nr;
                            ns[2 * rbt + 1] = nc;
                        }
                    }
                    // Check if we should explore this state further
                    int& b = best.try_emplace(ns, INT_MAX).first->second;
                    if (g + 1 < b) {
                        b = g + 1;
                        q.push({g + 1 + h(m, ns), g + 1, ns});
                    }
                }
            }
            CHECK(false);
            return -1;
        };
        part2 = 1;
        for (const maze_t& m : mazes) {
            int dist = a_star(m);
            part2 *= dist;
        }
    }

    // Output answers
    println("Part 1: {}", part1);
    println("Part 2: {}", part2);

    return 0;
}
