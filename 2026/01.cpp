/*
 * Problem 1, Advent of Code 2026
 * Danjel McGougan
 */

#include <algorithm>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <print>
#include <ranges>
#include <source_location>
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
    vector<int> nums;
    for (int v; in >> v;) {
        CHECK(v >= 0);
        nums.push_back(v);
    }
    CHECK(!nums.empty());

    // Common
    vector<int> hist(ranges::max(nums) + 1);
    for (int n : nums) ++hist[n];
    vector<pair<int, int>> freq;
    for (int i = 0; i < int(hist.size()); ++i) {
        if (hist[i]) freq.emplace_back(hist[i], i);
    }
    CHECK(freq.size() >= 3);
    ranges::sort(freq);
    int fsize = freq.size();

    // Solve part 1
    ll part1 = ll(freq[fsize - 1].second) * freq[fsize - 2].second * freq[fsize - 3].second;

    // Solve part 2
    ll part2 = ll(freq[0].second) * freq[1].second * freq[2].second;

    // Output answers
    println("Part 1: {}", part1);
    println("Part 2: {}", part2);

    return 0;
}
