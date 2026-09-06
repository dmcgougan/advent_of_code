/*
 * Problem 20, Advent of Code 2016
 * Danjel McGougan
 */

#include <algorithm>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <print>
#include <ranges>
#include <source_location>
#include <sstream>
#include <string>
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
    constexpr ll MAX_IP = (1ll << 32) - 1;
    vector<pair<ll, ll>> blacklist;
    for (string line; getline(in, line);) {
        stringstream ss(line);
        auto& [from, to] = blacklist.emplace_back();
        CHECK(ss >> from);
        CHECK(ss.get() == '-');
        CHECK(ss >> to);
        CHECK(from >= 0 && from <= MAX_IP);
        CHECK(to >= 0 && to <= MAX_IP);
        CHECK(from <= to);
    }

    // Common
    std::ranges::sort(blacklist);

    // Solve part 1
    ll part1 = -1;
    {
        // Highest IP we have seen so far in the blacklist
        ll cur = -1;
        for (const auto& [from, to] : blacklist) {
            if (from > cur) {
                // cur is lower than the interval
                //   *  |------|
                if (from > cur + 1) {
                    // Found lowest allowed IP
                    part1 = cur + 1;
                    break;
                }
                cur = to;
            } else if (to > cur) {
                // cur is inside the interval
                //   |---*--|
                cur = to;
            } else {
                //  cur is higher than the interval
                //    |------|  *
            }
        }
        if (part1 < 0) {
            CHECK(cur + 1 <= MAX_IP);
            part1 = cur + 1;
        }
    }

    // Solve part 2
    ll part2 = 0;
    {
        // Highest IP we have seen so far in the blacklist
        ll cur = -1;
        for (const auto& [from, to] : blacklist) {
            if (from > cur) {
                // cur is lower than the interval
                //   *  |------|
                // Add the IPs that are not covered by the blacklist
                part2 += from - cur - 1;
                cur = to;
            } else if (to > cur) {
                // cur is inside the interval
                //   |---*--|
                cur = to;
            } else {
                //  cur is higher than the interval
                //    |------|  *
            }
        }
        part2 += MAX_IP - cur;
    }

    // Output answers
    println("Part 1: {}", part1);
    println("Part 2: {}", part2);

    return 0;
}
