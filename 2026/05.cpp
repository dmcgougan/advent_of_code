/*
 * Problem 5, Advent of Code 2026
 * Danjel McGougan
 */

#include <cstdlib>
#include <fstream>
#include <iostream>
#include <print>
#include <queue>
#include <source_location>
#include <string>
#include <unordered_set>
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

static vector<string_view> split(string_view s, char sep = ' ')
{
    vector<string_view> ret;
    size_t p, start = 0;
    while ((p = s.find(sep, start)) != string_view::npos) {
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
    string input;
    CHECK(getline(in, input) && !input.empty() && in.peek() == istream::traits_type::eof());
    enum op_t
    {
        OP_APPEND,
        OP_MUL,
        OP_DIV,
        OP_REPLACE,
        OP_OCT,
        OP_BKSP
    };
    struct button
    {
        enum op_t op;
        int p0 = 0;
        int p1 = 0;
    };
    vector<button> buttons;
    for (string_view b : split(input)) {
        int bsize = b.size();
        auto digit = [](char c) {
            CHECK(c >= '0' && c <= '9');
            return c - '0';
        };
        CHECK(bsize > 2 && b[0] == '[' && b[bsize - 1] == ']');
        if (bsize == 3) {
            buttons.push_back({OP_APPEND, digit(b[1])});
        } else if (bsize == 4 && b[1] == '*') {
            buttons.push_back({OP_MUL, digit(b[2])});
        } else if (bsize == 4 && b[1] == '/') {
            buttons.push_back({OP_DIV, digit(b[2])});
        } else if (b == "[oct]") {
            buttons.push_back({OP_OCT});
        } else if (b == "[bksp]") {
            buttons.push_back({OP_BKSP});
        } else if (bsize == 6 && b.substr(2, 2) == "->") {
            buttons.push_back({OP_REPLACE, digit(b[1]), digit(b[4])});
        } else {
            CHECK(false);
        }
    }

    // Press the specified button and calculate the new screen contents
    auto press = [](int screen, const button& b) {
        switch (b.op) {
        case OP_APPEND:
            screen = screen * 10 + b.p0;
            break;
        case OP_MUL:
            screen *= b.p0;
            break;
        case OP_DIV:
            screen /= b.p0;
            break;
        case OP_REPLACE: {
            int s = screen;
            int p = 1;
            screen = 0;
            do {
                screen += p * (s % 10 == b.p0 ? b.p1 : s % 10);
                p *= 10;
                s /= 10;
            } while (s);
            break;
        }
        case OP_OCT: {
            int s = screen;
            int p = 1;
            screen = 0;
            do {
                screen += p * (s % 8);
                p *= 10;
                s /= 8;
            } while (s);
            break;
        }
        case OP_BKSP:
            screen /= 10;
            break;
        }
        return screen;
    };

    // Search the graph of reachable screen contents with given limits
    auto bfs = [&](int depth_limit = 0, int screen_limit = 0) {
        int result = 0;
        unordered_set<int> visited;
        queue<pair<int, int>> q;
        visited.insert(0);
        q.push({0, 0});
        while (!q.empty()) {
            auto [s, d] = q.front();
            q.pop();
            for (const auto& b : buttons) {
                int ns = press(s, b);
                if (screen_limit && ns > screen_limit) continue;
                if (visited.insert(ns).second) {
                    result += ns;
                    if (depth_limit && d + 1 == depth_limit) continue;
                    q.push({ns, d + 1});
                }
            }
        }
        return result;
    };

    // Solve part 1
    int part1 = bfs(3);

    // Solve part 2
    int part2 = bfs(0, 9999);

    // Output answers
    println("Part 1: {}", part1);
    println("Part 2: {}", part2);

    return 0;
}
