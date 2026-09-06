/*
 * Problem 7, Advent of Code 2016
 * Danjel McGougan
 */

#include <array>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <print>
#include <source_location>
#include <string>
#include <string_view>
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

static vector<string> split_any_of(string_view s, string_view chars)
{
    vector<string> ret;
    size_t p, start = 0;
    while ((p = s.find_first_of(chars, start)) != string_view::npos) {
        if (p > start) ret.emplace_back(s.substr(start, p - start));
        start = p + 1;
    }
    if (start < s.size()) ret.emplace_back(s.substr(start));
    return ret;
}

int main(int argc, char* argv[])
{
    // Get input stream
    ifstream file;
    istream& in = (argc > 1 ? (file.open(argv[1]), file) : cin);
    CHECK(in);

    // Parse input
    vector<array<vector<string>, 2>> ips;
    for (string line; getline(in, line);) {
        auto& a = ips.emplace_back();
        vector<string> v = split_any_of(line, "[]");
        for (size_t i = 0; i < v.size(); ++i) a[i & 1].emplace_back(std::move(v[i]));
    }
    CHECK(!ips.empty());

    // Solve part 1
    int part1 = 0;
    {
        auto abba = [](string_view s) {
            for (size_t i = 0; i + 3 < s.size(); ++i) {
                if (s[i] != s[i + 1] && s[i] == s[i + 3] && s[i + 1] == s[i + 2]) return true;
            }
            return false;
        };
        for (const auto& [outside, inside] : ips) {
            bool found = false;
            for (const string& s : outside) {
                if (!abba(s)) continue;
                found = true;
                break;
            }
            if (!found) continue;
            for (const string& s : inside) {
                if (!abba(s)) continue;
                found = false;
                break;
            }
            if (found) ++part1;
        }
    }

    // Solve part 2
    int part2 = 0;
    {
        auto find = [](const vector<string>& v, string_view f) {
            for (const string& s : v) {
                if (s.find(f) != string::npos) return true;
            }
            return false;
        };
        for (const auto& [outside, inside] : ips) {
            for (const string& s : outside) {
                bool found = false;
                for (size_t i = 0; i + 2 < s.size(); ++i) {
                    if (s[i] != s[i + 2] || s[i] == s[i + 1]) continue;
                    char bab[3]{s[i + 1], s[i], s[i + 1]};
                    if (find(inside, string_view(bab, 3))) {
                        found = true;
                        break;
                    }
                }
                if (found) {
                    ++part2;
                    break;
                }
            }
        }
    }

    // Output answers
    println("Part 1: {}", part1);
    println("Part 2: {}", part2);

    return 0;
}
