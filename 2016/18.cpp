/*
 * Problem 18, Advent of Code 2016
 * Danjel McGougan
 */

#include <cstdlib>
#include <fstream>
#include <iostream>
#include <print>
#include <source_location>
#include <string>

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
    string tiles;
    CHECK(getline(in, tiles));

    // Common
    auto safe_tiles = [&](int lines) {
        int count = 0;
        for (char c : tiles) count += (c == '.');
        string cur = tiles;
        string next;
        for (int i = 1; i < lines; ++i) {
            next.clear();
            for (size_t t = 0; t < cur.size(); ++t) {
                char c = ".^.^^.^."[(t > 0 && cur[t - 1] == '^' ? 4 : 0) + (cur[t] == '^' ? 2 : 0) +
                                    (t + 1 < cur.size() && cur[t + 1] == '^')];
                if (c == '.') ++count;
                next += c;
            }
            swap(cur, next);
        }
        return count;
    };

    // Solve part 1
    int part1 = safe_tiles(40);

    // Solve part 2
    int part2 = safe_tiles(400000);

    // Output answers
    println("Part 1: {}", part1);
    println("Part 2: {}", part2);

    return 0;
}
