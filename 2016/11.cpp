/*
 * Problem 11, Advent of Code 2016
 * Danjel McGougan
 */

#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <print>
#include <queue>
#include <regex>
#include <source_location>
#include <string>
#include <string_view>
#include <tuple>
#include <unordered_map>
#include <unordered_set>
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
    constexpr int max_types = 8;
    constexpr int floors = 4;
    array<int, max_types> chip_locations;
    array<int, max_types> gen_locations;
    int types = 0;
    {
        unordered_map<string, int> ids;
        auto get_id = [&](const string& type) {
            auto it = ids.find(type);
            if (it != ids.end()) {
                return it->second;
            }
            int id = types++;
            CHECK(id < max_types);
            ids.emplace(type, id);
            return id;
        };
        regex chip_re(R"((\w+)-compatible microchip)");
        regex gen_re(R"((\w+) generator)");
        constexpr string_view fnames[]{"first", "second", "third", "fourth"};
        static_assert(size(fnames) == floors);
        for (string line; getline(in, line);) {
            // Extract floor number (use zero-based floors)
            size_t fnum = 0;
            while (fnum < size(fnames) && !line.contains(fnames[fnum])) ++fnum;
            CHECK(fnum < size(fnames));

            // Extract chips
            for (sregex_iterator it(line.begin(), line.end(), chip_re), end; it != end; ++it) {
                int id = get_id((*it)[1].str());
                chip_locations[id] = fnum;
            }

            // Extract generators
            for (sregex_iterator it(line.begin(), line.end(), gen_re), end; it != end; ++it) {
                int id = get_id((*it)[1].str());
                gen_locations[id] = fnum;
            }
        }
    }

    // Common
    auto bfs = [&]() -> int {
        // Check if items are in valid locations
        auto valid = [&](uint32_t items) {
            for (int i = 0; i < types; ++i) {
                // If the chip is with its generator then all fine
                unsigned cfloor = items >> (2 * i) & 3;
                if (cfloor == (items >> (2 * types + 2 * i) & 3)) continue;
                // Check if there are other generators on the same floor as this chip
                for (int j = 0; j < types; ++j) {
                    if ((items >> (2 * types + 2 * j) & 3) == cfloor) return false;
                }
            }
            return true;
        };

        // Normalize the state of item locations since all types are equivalent
        auto normalize = [&](uint32_t items) {
            // Collect pairs for each type
            array<pair<uint8_t, uint8_t>, max_types> pairs;
            for (int i = 0; i < types; ++i) {
                pairs[i].first = items >> (2 * i) & 3u;
                pairs[i].second = items >> (2 * types + 2 * i) & 3u;
            }
            // Sort the pairs
            sort(pairs.begin(), pairs.begin() + types);
            // Re-pack
            uint32_t nitems = 0xffffffffu << (4 * types);
            for (int i = 0; i < types; ++i) {
                nitems |= uint32_t(pairs[i].first) << (2 * i);
                nitems |= uint32_t(pairs[i].second) << (2 * types + 2 * i);
            }
            return nitems;
        };

        // Build the initial state; contruct it so 0xffffffff means all is on fourth floor
        uint32_t items_init = 0xffffffffu << 4 * types;
        for (int i = 0; i < types; ++i) {
            items_init |= (chip_locations[i] << (2 * i));
            items_init |= (gen_locations[i] << (2 * types + 2 * i));
        }
        items_init = normalize(items_init);

        // BFS
        unordered_set<uint64_t> seen;
        seen.reserve(20000);
        queue<tuple<int, uint8_t, uint32_t>> q;
        seen.insert(items_init);
        q.push({0, 0, items_init});
        while (!q.empty()) {
            auto [moves, efloor, items] = q.front();
            q.pop();
            if (items == 0xffffffffu) {
                // Everything is on the fourth floor
                return moves;
            }
            // Check which moves we can do
            for (int i = 0; i < 2 * types; i++) {
                for (int j = i; j < 2 * types; j++) {
                    // j == i means we only take one item (i)
                    if ((items >> (2 * i) & 3) != efloor) continue;
                    if (i != j && (items >> (2 * j) & 3) != efloor) continue;
                    if (efloor > 0) {
                        // Go down
                        uint32_t nitems = items - (1u << (2 * i)) - (i != j ? (1u << (2 * j)) : 0);
                        if (valid(nitems)) {
                            nitems = normalize(nitems);
                            uint8_t nefloor = efloor - 1;
                            if (seen.insert(uint64_t(nefloor) << 32 | nitems).second) {
                                q.emplace(moves + 1, nefloor, nitems);
                            }
                        }
                    }
                    if (efloor + 1 < floors) {
                        // Go up
                        uint32_t nitems = items + (1u << (2 * i)) + (i != j ? (1u << (2 * j)) : 0);
                        if (valid(nitems)) {
                            nitems = normalize(nitems);
                            uint8_t nefloor = efloor + 1;
                            if (seen.insert(uint64_t(nefloor) << 32 | nitems).second) {
                                q.emplace(moves + 1, nefloor, nitems);
                            }
                        }
                    }
                }
            }
        }
        CHECK(false);
        unreachable();
    };

    // Solve part 1
    int part1 = bfs();

    // Solve part 2
    int part2;
    {
        // Add the two extra types: elerium and dilithium
        CHECK(types + 2 <= max_types);
        chip_locations[types] = 0;
        gen_locations[types++] = 0;
        chip_locations[types] = 0;
        gen_locations[types++] = 0;
        part2 = bfs();
    }

    // Output answers
    println("Part 1: {}", part1);
    println("Part 2: {}", part2);

    return 0;
}
