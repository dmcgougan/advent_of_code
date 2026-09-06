/*
 * Problem 21, Advent of Code 2016
 * Danjel McGougan
 */

#include <algorithm>
#include <charconv>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <print>
#include <source_location>
#include <string>
#include <string_view>
#include <system_error>
#include <tuple>
#include <utility>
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

static string_view get_word(string_view s, size_t idx)
{
    for (size_t w = 0, p = 0, end;; p = end + 1) {
        CHECK(p < s.size());
        end = min(s.find(' ', p), s.size());
        if (p != end && w++ == idx) return s.substr(p, end - p);
    }
}

static int parse_int(string_view s)
{
    int value;
    auto [ptr, ec] = from_chars(s.data(), s.data() + s.size(), value);
    CHECK(ec == errc() && ptr != s.data());
    return value;
}

int main(int argc, char* argv[])
{
    // Get input stream
    ifstream file;
    istream& in = (argc > 1 ? (file.open(argv[1]), file) : cin);
    CHECK(in);

    // Parse input
    enum op_t
    {
        OP_SWAP_POS,
        OP_SWAP_LETTER,
        OP_ROT_LEFT,
        OP_ROT_RIGHT,
        OP_ROT_LETTER,
        OP_REVERSE,
        OP_MOVE,
    };
    constexpr int PLEN = 8;
    vector<tuple<op_t, int, int>> ops;
    for (string line; getline(in, line);) {
        auto& [op, p0, p1] = ops.emplace_back();
        if (line.starts_with("swap position")) {
            op = OP_SWAP_POS;
            p0 = parse_int(get_word(line, 2));
            p1 = parse_int(get_word(line, 5));
            CHECK(p0 >= 0 && p0 < PLEN);
            CHECK(p1 >= 0 && p1 < PLEN);
        } else if (line.starts_with("swap letter")) {
            op = OP_SWAP_LETTER;
            p0 = get_word(line, 2)[0];
            p1 = get_word(line, 5)[0];
            CHECK(p0 >= 'a' && p0 <= 'h');
            CHECK(p1 >= 'a' && p1 <= 'h');
        } else if (line.starts_with("rotate left")) {
            op = OP_ROT_LEFT;
            p0 = parse_int(get_word(line, 2));
            CHECK(p0 >= 0 && p0 < PLEN);
        } else if (line.starts_with("rotate right")) {
            op = OP_ROT_RIGHT;
            p0 = parse_int(get_word(line, 2));
            CHECK(p0 >= 0 && p0 < PLEN);
        } else if (line.starts_with("rotate based")) {
            op = OP_ROT_LETTER;
            p0 = get_word(line, 6)[0];
            CHECK(p0 >= 'a' && p0 <= 'h');
        } else if (line.starts_with("reverse")) {
            op = OP_REVERSE;
            p0 = parse_int(get_word(line, 2));
            p1 = parse_int(get_word(line, 4));
            CHECK(p0 >= 0 && p0 < PLEN);
            CHECK(p1 >= 0 && p1 < PLEN);
        } else {
            CHECK(line.starts_with("move"));
            op = OP_MOVE;
            p0 = parse_int(get_word(line, 2));
            p1 = parse_int(get_word(line, 5));
            CHECK(p0 >= 0 && p0 < PLEN);
            CHECK(p1 >= 0 && p1 < PLEN);
        }
    }

    // Common
    auto transform = [&ops = std::as_const(ops)](string_view p_init, bool backwards = false) {
        CHECK(p_init.size() == PLEN);
        string pass(p_init);
        auto pos = [&](int c) {
            for (int i = 0; i < PLEN; ++i) {
                if (pass[i] == c) return i;
            }
            CHECK(false);
            unreachable();
        };
        for (size_t i = 0; i < ops.size(); ++i) {
            auto [op, p0, p1] = (backwards ? ops[ops.size() - 1 - i] : ops[i]);
            switch (op) {
            case OP_SWAP_POS:
                swap(pass[p0], pass[p1]);
                break;
            case OP_SWAP_LETTER:
                swap(pass[pos(p0)], pass[pos(p1)]);
                break;
            case OP_ROT_LEFT:
                rotate(pass.begin(), pass.begin() + (backwards ? PLEN - p0 : p0), pass.end());
                break;
            case OP_ROT_RIGHT:
                rotate(pass.begin(), pass.begin() + (backwards ? p0 : PLEN - p0), pass.end());
                break;
            case OP_ROT_LETTER: {
                static constexpr int rl_undo[8] = {1, 1, 6, 2, 7, 3, 0, 4};
                int p = pos(p0);
                rotate(pass.begin(),
                       pass.begin() + (backwards ? rl_undo[p] : PLEN - (p + 1 + (p >= 4)) % PLEN),
                       pass.end());
                break;
            }
            case OP_REVERSE:
                reverse(pass.begin() + p0, pass.begin() + p1 + 1);
                break;
            case OP_MOVE: {
                if (backwards) swap(p0, p1);
                int c = pass[p0];
                pass.erase(pass.begin() + p0);
                pass.insert(pass.begin() + p1, c);
                break;
            }
            default:
                CHECK(false);
            }
        }
        return pass;
    };

    // Solve part 1
    string part1 = transform("abcdefgh");

    // Solve part 2
    string part2 = transform("fbgdceah", true);

    // Output answers
    println("Part 1: {}", part1);
    println("Part 2: {}", part2);

    return 0;
}
