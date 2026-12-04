/*
 * Problem 4, Advent of Code 2026
 * Danjel McGougan
 */

#include <cstdlib>
#include <fstream>
#include <iostream>
#include <print>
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
    vector<string> list;
    for (string line; getline(in, line);) {
        list.emplace_back(std::move(line));
    }
    CHECK(!list.empty());

    // Try if a specific instruction length works for a barcode
    auto try_len = [](string_view s, int len) {
        int slen = s.size();
        for (int i = 0; i < len; ++i) {
            // Test if instruction position i works
            char c = 0;
            for (int p = i; p < slen; p += len) {
                if (s[p] == '?' || s[p] == c) continue;
                if (c) return false;
                c = s[p];
            }
        }
        return true;
    };

    // Find the minimum length instruction for a barcode
    auto find_min = [&](string_view s) {
        for (int len = 1;; ++len) {
            if (try_len(s, len)) return len;
        }
    };

    // Solve part 1
    int part1 = 0;
    for (const string& s : list) {
        part1 += find_min(s);
    }

    // Solve part 2
    string s;
    for (const string& sl : list) s += sl;
    int part2 = find_min(s);

    // Output answers
    println("Part 1: {}", part1);
    println("Part 2: {}", part2);

    return 0;
}
