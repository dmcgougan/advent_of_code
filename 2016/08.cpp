/*
 * Problem 8, Advent of Code 2016
 * Danjel McGougan
 */

#include <cstdio>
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
    constexpr int rows = 6;
    constexpr int cols = 50;
    enum op_t
    {
        OP_RECT,
        OP_ROT_ROW,
        OP_ROT_COL,
    };
    vector<tuple<op_t, int, int>> ops;
    for (string line; getline(in, line);) {
        auto& [op, a, b] = ops.emplace_back();
        if (line.starts_with("rect")) {
            op = OP_RECT;
            CHECK(sscanf(line.c_str(), "rect %dx%d", &a, &b) == 2);
            CHECK(a >= 0 && a < cols);
            CHECK(b >= 0 && b < rows);
        } else if (line.starts_with("rotate row")) {
            op = OP_ROT_ROW;
            CHECK(sscanf(line.c_str(), "rotate row y=%d by %d", &a, &b) == 2);
            CHECK(a >= 0 && a < rows);
            CHECK(b >= 0);
        } else {
            CHECK(line.starts_with("rotate column"));
            op = OP_ROT_COL;
            CHECK(sscanf(line.c_str(), "rotate column x=%d by %d", &a, &b) == 2);
            CHECK(a >= 0 && a < cols);
            CHECK(b >= 0);
        }
    }
    CHECK(!ops.empty());

    // Common
    vector<string> display(rows, string(cols, '.'));
    {
        string s;
        for (const auto& [op, a, b] : ops) {
            if (op == OP_RECT) {
                for (int r = 0; r < b; ++r) {
                    for (int c = 0; c < a; ++c) display[r][c] = '#';
                }
            } else if (op == OP_ROT_ROW) {
                s = display[a];
                int n = cols - b % cols;
                for (int c = 0; c < cols; ++c) display[a][c] = s[(c + n) % cols];
            } else {
                CHECK(op == OP_ROT_COL);
                s.clear();
                for (int r = 0; r < rows; ++r) s += display[r][a];
                int n = rows - b % rows;
                for (int r = 0; r < rows; ++r) display[r][a] = s[(r + n) % rows];
            }
        }
    }

    // Solve part 1
    int part1 = 0;
    {
        for (int r = 0; r < rows; ++r) {
            for (int c = 0; c < cols; ++c) {
                if (display[r][c] == '#') ++part1;
            }
        }
    }
    println("Part 1: {}", part1);

    // Solve part 2
    println("Part 2:");
    {
        for (int r = 0; r < rows; ++r) {
            println("{}", display[r]);
        }
    }

    return 0;
}
