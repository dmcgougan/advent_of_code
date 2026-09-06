/*
 * Problem 3, Advent of Code 2016
 * Danjel McGougan
 */

#include <array>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <print>
#include <source_location>
#include <sstream>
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
    vector<array<int, 3>> triangles;
    for (string line; getline(in, line);) {
        auto& a = triangles.emplace_back();
        stringstream ss(line);
        CHECK(ss >> a[0]);
        CHECK(ss >> a[1]);
        CHECK(ss >> a[2]);
    }
    int tsize = triangles.size();
    CHECK(tsize > 0 && tsize % 3 == 0);

    // Solve part 1
    int part1 = 0;
    {
        for (auto [a, b, c] : triangles) {
            if (a + b > c && a + c > b && b + c > a) ++part1;
        }
    }

    // Solve part 2
    int part2 = 0;
    {
        for (int i = 0; i + 2 < tsize; i += 3) {
            for (int j = 0; j < 3; ++j) {
                int a = triangles[i][j];
                int b = triangles[i + 1][j];
                int c = triangles[i + 2][j];
                if (a + b > c && a + c > b && b + c > a) ++part2;
            }
        }
    }

    // Output answers
    println("Part 1: {}", part1);
    println("Part 2: {}", part2);

    return 0;
}
