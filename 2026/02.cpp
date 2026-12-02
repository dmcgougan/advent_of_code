/*
 * Problem 2, Advent of Code 2026
 * Danjel McGougan
 */

#include <cstdlib>
#include <fstream>
#include <iostream>
#include <print>
#include <ranges>
#include <source_location>
#include <string>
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

int main(int argc, char* argv[])
{
    // Get input stream
    ifstream file;
    istream& in = (argc > 1 ? (file.open(argv[1]), file) : cin);
    CHECK(in);

    // Parse input
    string data;
    CHECK(getline(in, data) && !data.empty() && in.peek() == istream::traits_type::eof());
    int dsize = data.size();

    // Common
    static constexpr string_view pattern = "roygbv";
    constexpr int psize = pattern.size();

    // Solve part 1
    int part1 = 0;
    {
        int pos = 0;
        for (char c : data) {
            do {
                pos = (pos + 1) % psize;
                ++part1;
            } while (pattern[pos] != c);
        }
    }

    // Solve part 2
    int part2 = 0;
    {
        vector<int> hist(256);
        for (char c : data) ++hist[c];
        int pos = 0;
        for (int i = 0; i < dsize; ++i) {
            // Pick a remaining item which takes us longest
            char pick;
            int max_len = 0;
            for (char candidate : pattern) {
                // Check if we have any remaining
                if (hist[candidate]) {
                    // Check how far it would take us
                    int len = 0;
                    int p = pos;
                    do {
                        p = (p + 1) % psize;
                        ++len;
                    } while (pattern[p] != candidate);
                    // Is this farther than we had before?
                    if (len > max_len) {
                        max_len = len;
                        pick = candidate;
                    }
                }
            }
            // Consume
            --hist[pick];
            // Walk
            do {
                pos = (pos + 1) % psize;
                ++part2;
            } while (pattern[pos] != pick);
        }
    }

    // Output answers
    println("Part 1: {}", part1);
    println("Part 2: {}", part2);

    return 0;
}
