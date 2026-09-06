/*
 * Problem 19, Advent of Code 2016
 * Danjel McGougan
 */

#include <cstdlib>
#include <deque>
#include <fstream>
#include <iostream>
#include <numeric>
#include <print>
#include <source_location>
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
    int elves;
    CHECK((in >> elves) && elves > 0);

    // Solve part 1
    int part1;
    {
        // Build ring of elves
        vector<int> next(elves + 1, 0);
        iota(next.begin(), next.end(), 1);
        next[elves] = 1;

        // Run until there is only one elf left
        int cur = 1;
        while (next[cur] != cur) {
            // Remove elf
            next[cur] = next[next[cur]];
            // Go to next elf
            cur = next[cur];
        }
        part1 = cur;
    }

    // Solve part 2
    int part2;
    {
        // Build ring of elves
        deque<int> left((elves + 1) / 2, 0);
        iota(left.begin(), left.end(), elves / 2 + 1);
        deque<int> right(elves / 2, 0);
        iota(right.begin(), right.end(), 1);

        // Run until there is only one elf left
        while (!right.empty()) {
            // Remove elf across
            CHECK(!left.empty());
            left.pop_front();
            // Go to next elf
            CHECK(!right.empty());
            left.push_back(right.front());
            right.pop_front();
            // Balance
            if (left.size() > right.size() + 1) {
                right.push_back(left.front());
                left.pop_front();
            }
        }
        part2 = left.front();
    }

    // Output answers
    println("Part 1: {}", part1);
    println("Part 2: {}", part2);

    return 0;
}
