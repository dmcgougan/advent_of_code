/*
 * Problem 4, Advent of Code 2016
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
#include <tuple>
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
    vector<tuple<string, int, string>> rooms;
    for (string line; getline(in, line);) {
        auto& [name, id, checksum] = rooms.emplace_back();
        size_t p = line.rfind('-');
        CHECK(p != string::npos);
        name = line.substr(0, p);
        id = atoi(line.c_str() + p + 1);
        p = line.rfind('[');
        CHECK(p != string::npos);
        checksum = line.substr(p + 1, line.size() - p - 2);
        CHECK(checksum.size() == 5);
    }

    // Common
    vector<pair<string, int>> clean_rooms;
    {
        // Remove decoy rooms
        vector<pair<int, char>> chars;
        for (auto& [name, id, checksum] : rooms) {
            array<int, 26> hist{};
            for (char c : name) {
                if (c == '-') continue;
                CHECK(c >= 'a' && c <= 'z');
                ++hist[c - 'a'];
            }
            chars.clear();
            for (int i = 0; i < 26; ++i) {
                if (hist[i]) chars.emplace_back(name.size() - hist[i], static_cast<char>('a' + i));
            }
            CHECK(chars.size() >= 5);
            ranges::sort(chars);
            bool ok = true;
            for (int i = 0; i < 5; ++i) {
                if (chars[i].second != checksum[i]) {
                    ok = false;
                    break;
                }
            }
            if (ok) clean_rooms.emplace_back(std::move(name), id);
        }
    }

    // Solve part 1
    int part1 = 0;
    {
        for (const auto& [_, id] : clean_rooms) {
            part1 += id;
        }
    }

    // Solve part 2
    int part2 = 0;
    {
        string decrypted;
        for (const auto& [name, id] : clean_rooms) {
            decrypted.clear();
            for (char c : name) {
                decrypted += (c == '-' ? ' ' : (c - 'a' + id) % ('z' - 'a' + 1) + 'a');
            }
            if (decrypted == "northpole object storage") {
                part2 = id;
                break;
            }
        }
    }

    // Output answers
    println("Part 1: {}", part1);
    println("Part 2: {}", part2);

    return 0;
}
