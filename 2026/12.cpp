/*
 * Problem 12, Advent of Code 2026
 * Danjel McGougan
 */

#include <array>
#include <cstdlib>
#include <fstream>
#include <functional>
#include <iostream>
#include <print>
#include <queue>
#include <source_location>
#include <string>
#include <string_view>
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

static vector<string_view> split(string_view s, char sep = ' ')
{
    vector<string_view> ret;
    size_t p, start = 0;
    while ((p = s.find(sep, start)) != string_view::npos) {
        if (p > start) ret.emplace_back(s.substr(start, p - start));
        start = p + 1;
    }
    if (start < s.size()) ret.emplace_back(s.substr(start));
    return ret;
}

int main(int argc, char* argv[])
{
    // Get input stream
    ifstream file;
    istream& in = (argc > 1 ? (file.open(argv[1]), file) : cin);
    CHECK(in);

    // Types
    static const int MAX_LEVEL = 9;
    struct room_t
    {
        vector<string> rec;
        vector<string> grid;
        // Level 0 is the mundane level
        bool dist_known[MAX_LEVEL + 1][4]{};
        ll dist[MAX_LEVEL + 1][4][4]{};  // (level, from,  to) -> distance (-1 if no path)
    };
    enum dir_t
    {
        UP,
        RIGHT,
        DOWN,
        LEFT
    };
    static constexpr int dir4[4][2] = {{-1, 0}, {0, 1}, {1, 0}, {0, -1}};

    // Parse input
    int rows = -1;
    int cols = -1;
    unordered_map<char, room_t> rooms;
    for (;;) {
        vector<string> rec;
        vector<string> grid;
        // Get room name
        string line;
        CHECK(getline(in, line));
        auto s = split(line);
        CHECK(s.size() == 2 && s[1].size() == 4);
        char name = s[1][1];
        CHECK(getline(in, line) && line.empty());
        // Get recursive map
        for (;;) {
            CHECK(getline(in, line));
            if (line.empty()) break;
            CHECK(rec.empty() || line.size() == rec[0].size());
            rec.emplace_back(std::move(line));
        }
        if (rows < 0) rows = rec.size();
        if (cols < 0) cols = rec[0].size();
        CHECK(int(rec.size()) == rows);
        CHECK(int(rec[0].size()) == cols);
        // Get mundane map
        while (getline(in, line) && !line.empty()) {
            CHECK(grid.empty() || line.size() == grid[0].size());
            grid.emplace_back(std::move(line));
        }
        CHECK(int(grid.size()) == rows);
        CHECK(int(grid[0].size()) == cols);
        rooms.emplace(name, room_t{std::move(rec), std::move(grid)});
        if (in.eof()) break;
        CHECK(getline(in, line) && line.empty());
    }
    auto inside = [&](int r, int c) { return r >= 0 && r < rows && c >= 0 && c < cols; };
    int opening[4][2] = {{0, cols / 2}, {rows / 2, cols - 1}, {rows - 1, cols / 2}, {rows / 2, 0}};

    // Calculate the paths through the mundane grids
    auto bfs = [&](const vector<string>& grid, int sr, int sc) {
        vector<vector<int>> dist(rows, vector<int>(cols, -1));
        queue<array<int, 2>> q;
        dist[sr][sc] = 0;
        q.push({sr, sc});
        while (!q.empty()) {
            auto [r, c] = q.front();
            q.pop();
            for (const auto& [dr, dc] : dir4) {
                int nr = r + dr;
                int nc = c + dc;
                if (!inside(nr, nc) || grid[nr][nc] == '#') continue;
                int& d = dist[nr][nc];
                if (d >= 0) continue;
                d = dist[r][c] + 1;
                q.push({nr, nc});
            }
        }
        return dist;
    };
    for (auto& [name, room] : rooms) {
        for (int from = 0; from < 4; ++from) {
            auto [sr, sc] = opening[from];
            CHECK(room.grid[sr][sc] == '.');
            auto dist = bfs(room.grid, sr, sc);
            for (int out = 0; out < 4; ++out) {
                auto [er, ec] = opening[out];
                room.dist[0][from][out] = dist[er][ec];
            }
            room.dist_known[0][from] = true;
        }
    }

    // The map is constructed in such a way that there is only ever a single
    // opening in the middle of each perimeter regardless of level.
    // For levels other than zero we need dijkstra since each step has a different cost.
    auto dijkstra = [&](this auto& self, room_t& room, int level, int sside) -> void {
        CHECK(level > 0);
        auto [sr, sc] = opening[sside];
        vector<vector<array<ll, 4>>> dist(rows, vector<array<ll, 4>>(cols, {-1, -1, -1, -1}));
        priority_queue<pair<ll, array<int, 3>>, vector<pair<ll, array<int, 3>>>, greater<>> pq;
        auto process = [&](int r, int c, int side, ll nd) {
            if (dist[r][c][side] < 0 || nd < dist[r][c][side]) {
                dist[r][c][side] = nd;
                pq.push({nd, {r, c, side}});
            }
        };
        process(sr, sc, sside, 0);
        while (!pq.empty()) {
            auto [d, s] = pq.top();
            pq.pop();
            auto [r, c, side] = s;
            if (d > dist[r][c][side]) continue;
            // Calculate the lower level tile distances if not already done
            room_t& lower = rooms.at(room.rec[r][c]);
            if (!lower.dist_known[level - 1][side]) {
                self(lower, level - 1, side);
            }
            CHECK(lower.dist_known[level - 1][side]);
            for (int to = 0; to < 4; to++) {
                if (to == side) continue;
                // Go from one side to another side of the same tile
                ll w = lower.dist[level - 1][side][to];
                if (w >= 0) process(r, c, to, d + w);
            }
            // Go to a neighbouring tile
            int nr = r + dir4[side][0];
            int nc = c + dir4[side][1];
            if (!inside(nr, nc)) continue;
            process(nr, nc, (side + 2) % 4, d + 1);
        }
        for (int to = 0; to < 4; ++to) {
            auto [r, c] = opening[to];
            room.dist[level][sside][to] = dist[r][c][to];
        }
        room.dist_known[level][sside] = true;
    };

    // Solve part 1
    room_t& roomT = rooms.at('T');
    dijkstra(roomT, MAX_LEVEL, LEFT);
    ll part1 = roomT.dist[MAX_LEVEL][LEFT][RIGHT];

    // Output answers
    println("Part 1: {}", part1);
    println("Part 2: <click>");

    return 0;
}
