/*
 * Problem 9, Advent of Code 2016
 * Danjel McGougan
 */

#include <charconv>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <print>
#include <source_location>
#include <string>
#include <string_view>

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

static int parse_int(string_view s)
{
    int value = 0;
    from_chars(s.data(), s.data() + s.size(), value);
    return value;
}

int main(int argc, char* argv[])
{
    // Get input stream
    ifstream file;
    istream& in = (argc > 1 ? (file.open(argv[1]), file) : cin);
    CHECK(in);

    // Parse input
    string data;
    CHECK(getline(in, data));

    // Common
    auto length = [](auto& self, string_view s, bool rec = false) -> ll {
        ll ret = 0;
        size_t p0, start = 0;
        while ((p0 = s.find('(', start)) != string_view::npos) {
            ret += p0 - start;
            size_t p1 = s.find('x', p0 + 1);
            CHECK(p1 != string_view::npos);
            size_t p2 = s.find(')', p1 + 1);
            CHECK(p2 != string_view::npos);
            int len = parse_int(s.substr(p0 + 1));
            int n = parse_int(s.substr(p1 + 1));
            CHECK(p2 + 1 + len <= s.size());
            if (rec) {
                ret += n * self(self, s.substr(p2 + 1, len), true);
            } else {
                ret += n * len;
            }
            start = p2 + 1 + len;
        }
        ret += s.size() - start;
        return ret;
    };

    // Solve part 1
    ll part1 = length(length, data);

    // Solve part 2
    ll part2 = length(length, data, true);

    // Output answers
    println("Part 1: {}", part1);
    println("Part 2: {}", part2);

    return 0;
}
