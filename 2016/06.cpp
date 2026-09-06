/*
 * Problem 6, Advent of Code 2016
 * Danjel McGougan
 */

#include <algorithm>
#include <array>
#include <climits>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <print>
#include <source_location>
#include <string>
#include <vector>

using namespace std;
namespace rng = std::ranges;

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
    vector<string> signal;
    for (string line; getline(in, line);) {
        CHECK(signal.empty() || line.size() == signal[0].size());
        signal.emplace_back(std::move(line));
    }
    CHECK(!signal.empty());
    int ssize = signal[0].size();

    // Solve both parts
    string part1;
    string part2;
    {
        for (int i = 0; i < ssize; ++i) {
            array<unsigned, 26> hist1{};
            array<unsigned, 26> hist2;
            hist2.fill(UINT_MAX);
            for (const string& s : signal) {
                CHECK(s[i] >= 'a' && s[i] <= 'z');
                ++hist1[s[i] - 'a'];
                ++hist2[s[i] - 'a'];
            }
            part1 += static_cast<char>(distance(hist1.begin(), rng::max_element(hist1)) + 'a');
            part2 += static_cast<char>(distance(hist2.begin(), rng::min_element(hist2)) + 'a');
        }
    }

    // Output answers
    println("Part 1: {}", part1);
    println("Part 2: {}", part2);

    return 0;
}
