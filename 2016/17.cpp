/*
 * Problem 17, Advent of Code 2016
 * Danjel McGougan
 */

#include <array>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <print>
#include <queue>
#include <source_location>
#include <string>
#include <string_view>
#include <tuple>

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

class md5_t
{
public:
    md5_t() { reset(); }

    void reset()
    {
        state[0] = 0x67452301;
        state[1] = 0xefcdab89;
        state[2] = 0x98badcfe;
        state[3] = 0x10325476;
        bytes = 0;
    }

    void data(uint8_t d)
    {
        msg[bytes++ & 63] = d;
        if ((bytes & 63) == 0) {
            process();
        }
    }

    void data(string_view s)
    {
        for (char c : s) data(c);
    }

    array<char, 32> hash()
    {
        static const char hex_digit[] = "0123456789abcdef";
        uint64_t bits = 8 * bytes;
        bytes &= 63;
        msg[bytes++] = 0x80;
        if (bytes > 56) {
            while (bytes != 64) msg[bytes++] = 0;
            process();
            bytes = 0;
        }
        while (bytes != 56) msg[bytes++] = 0;
        for (int i = 0; i < 8; ++i) {
            msg[bytes++] = bits & 255;
            bits >>= 8;
        }
        process();
        array<char, 32> h;
        for (int i = 0; i < 4; ++i) {
            h[8 * i] = hex_digit[(state[i] >> 4) & 15];
            h[8 * i + 1] = hex_digit[state[i] & 15];
            h[8 * i + 2] = hex_digit[(state[i] >> 12) & 15];
            h[8 * i + 3] = hex_digit[(state[i] >> 8) & 15];
            h[8 * i + 4] = hex_digit[(state[i] >> 20) & 15];
            h[8 * i + 5] = hex_digit[(state[i] >> 16) & 15];
            h[8 * i + 6] = hex_digit[(state[i] >> 28) & 15];
            h[8 * i + 7] = hex_digit[(state[i] >> 24) & 15];
        }
        reset();
        return h;
    }

private:
    uint32_t M(size_t i) const
    {
        return msg[4 * i] | msg[4 * i + 1] << 8 | msg[4 * i + 2] << 16 | msg[4 * i + 3] << 24;
    }

    void process()
    {
        uint32_t a = state[0], b = state[1], c = state[2], d = state[3];
        auto FF = [&](size_t i) {
            a += ((b & c) | (~b & d)) + M(i) + K[i];
            a = ((a << 7) | (a >> (32 - 7))) + b;
            d += ((a & b) | (~a & c)) + M(i + 1) + K[i + 1];
            d = ((d << 12) | (d >> (32 - 12))) + a;
            c += ((d & a) | (~d & b)) + M(i + 2) + K[i + 2];
            c = ((c << 17) | (c >> (32 - 17))) + d;
            b += ((c & d) | (~c & a)) + M(i + 3) + K[i + 3];
            b = ((b << 22) | (b >> (32 - 22))) + c;
        };
        FF(0);
        FF(4);
        FF(8);
        FF(12);
        auto GG = [&](size_t i) {
            a += ((b & d) | (c & ~d)) + M((5 * i + 1) & 15) + K[i];
            a = ((a << 5) | (a >> (32 - 5))) + b;
            d += ((a & c) | (b & ~c)) + M((5 * i + 6) & 15) + K[i + 1];
            d = ((d << 9) | (d >> (32 - 9))) + a;
            c += ((d & b) | (a & ~b)) + M((5 * i + 11) & 15) + K[i + 2];
            c = ((c << 14) | (c >> (32 - 14))) + d;
            b += ((c & a) | (d & ~a)) + M((5 * i + 0) & 15) + K[i + 3];
            b = ((b << 20) | (b >> (32 - 20))) + c;
        };
        GG(16);
        GG(20);
        GG(24);
        GG(28);
        auto HH = [&](size_t i) {
            a += (b ^ c ^ d) + M((3 * i + 5) & 15) + K[i];
            a = ((a << 4) | (a >> (32 - 4))) + b;
            d += (a ^ b ^ c) + M((3 * i + 8) & 15) + K[i + 1];
            d = ((d << 11) | (d >> (32 - 11))) + a;
            c += (d ^ a ^ b) + M((3 * i + 11) & 15) + K[i + 2];
            c = ((c << 16) | (c >> (32 - 16))) + d;
            b += (c ^ d ^ a) + M((3 * i + 14) & 15) + K[i + 3];
            b = ((b << 23) | (b >> (32 - 23))) + c;
        };
        HH(32);
        HH(36);
        HH(40);
        HH(44);
        auto II = [&](size_t i) {
            a += (c ^ (b | ~d)) + M((7 * i + 0) & 15) + K[i];
            a = ((a << 6) | (a >> (32 - 6))) + b;
            d += (b ^ (a | ~c)) + M((7 * i + 7) & 15) + K[i + 1];
            d = ((d << 10) | (d >> (32 - 10))) + a;
            c += (a ^ (d | ~b)) + M((7 * i + 14) & 15) + K[i + 2];
            c = ((c << 15) | (c >> (32 - 15))) + d;
            b += (d ^ (c | ~a)) + M((7 * i + 5) & 15) + K[i + 3];
            b = ((b << 21) | (b >> (32 - 21))) + c;
        };
        II(48);
        II(52);
        II(56);
        II(60);
        state[0] += a;
        state[1] += b;
        state[2] += c;
        state[3] += d;
    }

    inline static const array<uint32_t, 64> K = [] {
        array<uint32_t, 64> K;
        for (size_t i = 0; i < size(K); ++i) {
            K[i] = static_cast<uint32_t>(floor((1ull << 32) * fabs(sin(i + 1))));
        }
        return K;
    }();

    uint32_t state[4];
    size_t bytes;
    array<uint8_t, 64> msg;
};

int main(int argc, char* argv[])
{
    // Get input stream
    ifstream file;
    istream& in = (argc > 1 ? (file.open(argv[1]), file) : cin);
    CHECK(in);

    // Parse input
    string passcode;
    CHECK(getline(in, passcode));

    // Common
    auto bfs = [&](bool longest = false) {
        md5_t md5;
        string result;
        queue<tuple<int, int, string>> q;
        q.emplace(0, 0, "");
        while (!q.empty()) {
            auto [row, col, path] = std::move(q.front());
            q.pop();
            if (row == 3 && col == 3) {
                result = std::move(path);
                if (longest) continue;
                break;
            }
            md5.data(passcode);
            md5.data(path);
            auto h = md5.hash();
            constexpr int dir[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
            for (size_t i = 0; i < 4; ++i) {
                if (h[i] < 'b') continue;
                const auto& [dr, dc] = dir[i];
                int nrow = row + dr;
                int ncol = col + dc;
                if (nrow < 0 || nrow > 3 || ncol < 0 || ncol > 3) continue;
                q.emplace(nrow, ncol, path + "UDLR"[i]);
            }
        }
        return result;
    };

    // Solve part 1
    string part1 = bfs();

    // Solve part 2
    size_t part2 = bfs(true).size();

    // Output answers
    println("Part 1: {}", part1);
    println("Part 2: {}", part2);

    return 0;
}
