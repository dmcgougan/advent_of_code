/*
 * Problem 9, Advent of Code 2026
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
#include <tuple>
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

    // Types
    using pos_t = array<int, 2>;
    enum conn_t
    {
        UNKNOWN,  // Unknown if a connection should exist
        PRESENT,  // A connection between the two tiles exists
        ABSENT    // A connection between the two tiles does not exist
    };
    struct tile_t
    {
        array<conn_t, 4> side{};  // Connections to the four neighbours
        int present = 0;          // Number of known present connections
        int absent = 0;           // Number of known absent connections
        pos_t endpoint{};         // The other endpoint of a trace segment
    };
    static constexpr int dir4[4][2] = {{-1, 0}, {0, 1}, {1, 0}, {0, -1}};
    static constexpr tuple<char, int, int> traces[] =
        {{'|', 5, 2}, {'-', 10, 3}, {'F', 6, 5}, {'7', 12, 7}, {'L', 3, 11}, {'J', 9, 13}};

    // Part 2 adds the constraint that the whole grid should be a closed loop using all tiles
    auto solve = [&](bool global_loop = false) {
        // Information for each tile
        vector<vector<tile_t>> tile(rows, vector<tile_t>(cols));
        for (int r = 0; r < rows; ++r) {
            for (int c = 0; c < cols; ++c) {
                tile[r][c].endpoint = {r, c};
            }
        }

        // Keep track of the number of connections we still need to make
        int cleft = rows * cols;

        // Queue of tiles that need attention
        queue<pos_t> q;

        // Update a connection between two tiles
        auto set = [&](int row, int col, int dir, conn_t state) {
            tile_t& t = tile[row][col];
            int nr = row + dir4[dir][0];
            int nc = col + dir4[dir][1];
            // Check if the neighbour is obstructed or off-grid
            if (!inside(nr, nc) || grid[nr][nc] == '#') {
                CHECK(state == ABSENT);
                if (t.side[dir] == ABSENT) return;
                CHECK(t.side[dir] == UNKNOWN);
                t.side[dir] = ABSENT;
                ++t.absent;
                q.push({row, col});
                return;
            }
            int ndir = (dir + 2) % 4;
            tile_t& nt = tile[nr][nc];
            CHECK(t.side[dir] == nt.side[ndir]);
            if (t.side[dir] == state) return;
            CHECK(t.side[dir] == UNKNOWN);
            if (state == PRESENT) {
                // Keep track of trace segments in the grid
                pos_t t_ep = t.endpoint;
                if (t_ep == pos_t{nr, nc}) {
                    // The new connection forms a loop; only allowed if this is the last one
                    CHECK(cleft == 1);
                } else {
                    // Join the two segments by updating each endpoint
                    pos_t nt_ep = nt.endpoint;
                    tile[t_ep[0]][t_ep[1]].endpoint = nt_ep;
                    tile[nt_ep[0]][nt_ep[1]].endpoint = t_ep;
                    q.push(t_ep);
                    q.push(nt_ep);
                }
                // Add a connection between this tile and its neighbour
                t.side[dir] = PRESENT;
                ++t.present;
                nt.side[ndir] = PRESENT;
                ++nt.present;
                --cleft;
            } else {
                // Prevent a connection between this tile and its neighbour
                CHECK(state == ABSENT);
                t.side[dir] = ABSENT;
                ++t.absent;
                nt.side[ndir] = ABSENT;
                ++nt.absent;
            }
            q.push({row, col});
            q.push({nr, nc});
        };

        // Initial pass
        for (int r = 0; r < rows; ++r) {
            for (int c = 0; c < cols; ++c) {
                char g = grid[r][c];
                if (g == '#') {
                    --cleft;
                    continue;
                }
                // Find neighbours that are obstructed or off-grid
                for (int d = 0; d < 4; ++d) {
                    int nr = r + dir4[d][0];
                    int nc = c + dir4[d][1];
                    if (!inside(nr, nc) || grid[nr][nc] == '#') set(r, c, d, ABSENT);
                }
                if (g == '.') {
                    continue;
                }
                // Add the connections given by already present traces
                for (auto [trace, dirs, _] : traces) {
                    if (g != trace) continue;
                    for (int d = 0; d < 4; ++d) {
                        set(r, c, d, dirs & (1 << d) ? PRESENT : ABSENT);
                    }
                    break;
                }
            }
        }

        // Deduce new connections and add them
        while (!q.empty()) {
            auto [r, c] = q.front();
            q.pop();
            const tile_t& t = tile[r][c];
            CHECK(t.present <= 2 && t.absent <= 2);
            if (t.present + t.absent == 4) {
                // Fully determined, nothing to do
                continue;
            }
            // Check if a new connection would form a non-global loop
            if (global_loop && t.present == 1 && cleft > 1) {
                for (int d = 0; d < 4; ++d) {
                    int nr = r + dir4[d][0];
                    int nc = c + dir4[d][1];
                    if (t.endpoint == pos_t{nr, nc}) {
                        // Yes, this would form a local loop; disallow it
                        if (t.side[d] == UNKNOWN) set(r, c, d, ABSENT);
                        break;
                    }
                }
            }
            if (t.present == 2) {
                // We have two present connections so the other two must be absent
                for (int d = 0; d < 4; ++d) {
                    if (t.side[d] == UNKNOWN) set(r, c, d, ABSENT);
                }
            } else if (t.absent == 2) {
                // We have two absent connections so the other two must be present
                for (int d = 0; d < 4; ++d) {
                    if (t.side[d] == UNKNOWN) set(r, c, d, PRESENT);
                }
            }
        }
        CHECK(!global_loop || cleft == 0);

        // Calculate score
        ll score = 0;
        for (int r = 0; r < rows; ++r) {
            for (int c = 0; c < cols; ++c) {
                const tile_t& t = tile[r][c];
                if (t.present != 2) continue;
                int pdirs = 0;
                for (int d = 0; d < 4; ++d) {
                    pdirs |= (t.side[d] == PRESENT ? (1 << d) : 0);
                }
                for (auto [_, dirs, time] : traces) {
                    if (dirs != pdirs) continue;
                    score += (c * 1000ll + r + 1) * time;
                    break;
                }
            }
        }

        return score;
    };

    // Output answers
    println("Part 1: {}", solve());
    println("Part 2: {}", solve(true));

    return 0;
}
