/*
 * Problem 16, Advent of Code 2016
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
    string state_init;
    CHECK(getline(in, state_init));

    // Common
    auto csum = [](string& s, size_t N) {
        s.reserve(2 * N);
        while (s.size() < N) {
            size_t slen = s.size();
            s += '0';
            for (size_t i = slen; i--;) {
                s += (s[i] == '1' ? '0' : '1');
            }
        }
        s.resize(N);
        CHECK(N % 2 == 0);
        do {
            size_t n = s.size() / 2;
            for (size_t i = 0; i < n; ++i) {
                s[i] = (s[2 * i] == s[2 * i + 1] ? '1' : '0');
            }
            s.resize(n);
        } while (s.size() % 2 == 0);
    };

    // Solve part 1
    string part1 = state_init;
    csum(part1, 272);

    // Solve part 2
    string part2 = state_init;
    csum(part2, 35651584);

    // Output answers
    println("Part 1: {}", part1);
    println("Part 2: {}", part2);

    return 0;
}
