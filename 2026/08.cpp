/*
 * Problem 8, Advent of Code 2026
 * Danjel McGougan
 */

#include <algorithm>
#include <charconv>
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <print>
#include <source_location>
#include <string>
#include <string_view>
#include <system_error>

using namespace std;
using ull = unsigned long long;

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

static string_view get_word(string_view s, size_t idx)
{
    for (size_t w = 0, p = 0, end;; p = end + 1) {
        CHECK(p < s.size());
        end = min(s.find(' ', p), s.size());
        if (p != end && w++ == idx) return s.substr(p, end - p);
    }
}

template <typename T = int>
static T parse_int(string_view s)
{
    T value;
    int off = s.size() && s.data()[0] == '+' ? 1 : 0;
    auto [ptr, ec] = from_chars(s.data() + off, s.data() + s.size(), value);
    CHECK(ec == errc{} && ptr == s.data() + s.size());
    return value;
}

int main(int argc, char* argv[])
{
    // Get input stream
    ifstream file;
    istream& in = (argc > 1 ? (file.open(argv[1]), file) : cin);
    CHECK(in);

    // Parse input
    string seed;
    size_t start, len;
    {
        string line;
        CHECK(getline(in, line));
        seed = get_word(line, 1);
        CHECK(getline(in, line));
        start = parse_int(get_word(line, 2));
        CHECK(getline(in, line));
        len = parse_int(get_word(line, 2));
        CHECK(!getline(in, line));
    }
    CHECK(start > 0);

    // Integer square root
    auto isqrt = [](ull x) {
        ull r = sqrtl(x);
        while (r * r > x) --r;
        while ((r + 1) * (r + 1) <= x) ++r;
        return r;
    };

    // Get the original character from where a later character gets copied
    auto get = [&](ull ix) {
        while (ix >= seed.size()) {
            // From where is character ix copied?
            ull k = ix - seed.size();
            ull line_ix = (isqrt(8 * k + 1) - 1) / 2;
            ull line_pos = k - line_ix * (line_ix + 1) / 2;
            ix = 2 * line_ix - line_pos;
        }
        return seed[ix];
    };

    // Get the password
    auto pass = [&](ull pos, size_t len) {
        string s;
        for (ull i = pos; i < pos + len; ++i) s += get(i);
        return s;
    };

    // Output answers
    println("Part 1: {}", pass(start - 1, len));
    println("Part 2: {}", pass(start + 100000000000000ull - 1, len));

    return 0;
}
