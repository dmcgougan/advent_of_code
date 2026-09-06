/*
 * Problem 15, Advent of Code 2016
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

static bool is_prime(int v)
{
    if (v == 2) return true;
    if (v < 2 || v % 2 == 0) return false;
    for (int i = 3; 1ll * i * i <= v; i += 2) {
        if (v % i == 0) return false;
    }
    return true;
}

static tuple<ll, ll, ll> egcd(ll a, ll b)
{
    if (b == 0) return make_tuple(a, 1, 0);
    auto [gcd, x1, y1] = egcd(b, a % b);
    return make_tuple(gcd, y1, x1 - (a / b) * y1);
}

int main(int argc, char* argv[])
{
    // Get input stream
    ifstream file;
    istream& in = (argc > 1 ? (file.open(argv[1]), file) : cin);
    CHECK(in);

    // Parse input
    vector<pair<int, int>> discs;
    pair<int, int> p2_disc;
    {
        int t = 1;
        for (string line; getline(in, line);) {
            int dnum, size, pos;
            CHECK(sscanf(line.c_str(),
                         "Disc #%d has %d positions; at time=0, it is at position %d.",
                         &dnum,
                         &size,
                         &pos) == 3);
            CHECK(dnum == t++ && is_prime(size));
            discs.emplace_back(size, (dnum + pos) % size);
        }
        p2_disc = {11, t % 11};
    }

    // Common; Chinese Remainder Theorem
    auto crt = [](const vector<pair<int, int>>& discs) {
        ll N = 1;
        for (const auto& [mod, _] : discs) {
            N *= mod;
        }
        ll result = 0;
        for (auto [mod, rem] : discs) {
            // Negate the remainder
            rem = (mod - rem % mod) % mod;
            auto [gcd, x, y] = egcd(N / mod, mod);
            CHECK(gcd == 1);
            result += rem * (N / mod) * ((x % mod + mod) % mod);
            result %= N;
        }
        return result;
    };

    // Solve part 1
    ll part1 = crt(discs);

    // Solve part 2
    discs.emplace_back(p2_disc);
    ll part2 = crt(discs);

    // Output answers
    println("Part 1: {}", part1);
    println("Part 2: {}", part2);

    return 0;
}
