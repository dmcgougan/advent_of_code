/*
 * Problem 5, Advent of Code 2016
 * Danjel McGougan
 */

#include <array>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <print>
#include <source_location>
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
        bits = 0;
        msg_bytes = 0;
    }

    void data(uint8_t d)
    {
        bits += 8;
        msg[msg_bytes++] = d;
        if (msg_bytes == 64) {
            process();
            msg_bytes = 0;
        }
    }

    void data(string_view s)
    {
        for (char c : s) data(c);
    }

    array<uint8_t, 16> hash()
    {
        msg[msg_bytes++] = 0x80;
        if (msg_bytes > 56) {
            while (msg_bytes != 64) msg[msg_bytes++] = 0;
            process();
            msg_bytes = 0;
        }
        while (msg_bytes != 56) msg[msg_bytes++] = 0;
        uint64_t b = bits;
        for (int i = 0; i < 8; ++i) {
            msg[msg_bytes++] = b & 255;
            b >>= 8;
        }
        process();
        array<uint8_t, 16> h;
        for (int i = 0; i < 4; ++i) {
            h[4 * i] = state[i] & 255;
            h[4 * i + 1] = (state[i] >> 8) & 255;
            h[4 * i + 2] = (state[i] >> 16) & 255;
            h[4 * i + 3] = (state[i] >> 24) & 255;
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
        CHECK(msg_bytes == 64);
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
    uint64_t bits;
    size_t msg_bytes;
    array<uint8_t, 64> msg;
};

int main(int argc, char* argv[])
{
    // Get input stream
    ifstream file;
    istream& in = (argc > 1 ? (file.open(argv[1]), file) : cin);
    CHECK(in);

    // Parse input
    string id;
    CHECK(getline(in, id));

    // Solve both parts
    string part1;
    string part2(8, 0);
    {
        md5_t md5;
        unsigned idx = 0;
        int p2_count = 0;
        while (p2_count < 8) {
            md5.data(id);
            char s[16];
            int k = 0;
            unsigned n = idx++;
            if (!n) s[k++] = 0;
            while (n) {
                s[k++] = n % 10;
                n /= 10;
            }
            while (k) md5.data(s[--k] + '0');
            auto h = md5.hash();
            if (h[0] == 0 && h[1] == 0 && (h[2] >> 4) == 0) {
                static const char hex_digit[] = "0123456789abcdef";
                int p = h[2] & 15;
                if (part1.size() < 8) part1 += hex_digit[p];
                if (p < 8 && !part2[p]) {
                    part2[p] = hex_digit[h[3] >> 4];
                    ++p2_count;
                }
            }
        }
    }

    // Output answers
    println("Part 1: {}", part1);
    println("Part 2: {}", part2);

    return 0;
}
