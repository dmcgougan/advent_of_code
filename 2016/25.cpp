/*
 * Problem 25, Advent of Code 2016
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
    enum op_t
    {
        OP_CPY_IR,
        OP_CPY_RR,
        OP_INC,
        OP_DEC,
        OP_JNZ_II,
        OP_JNZ_IR,
        OP_JNZ_RI,
        OP_JNZ_RR,
        OP_OUT_I,
        OP_OUT_R,
    };
    vector<tuple<op_t, int, int>> prg;
    for (string line; getline(in, line);) {
        auto is_i = [](const string& s) {
            return !s.empty() && ((s[0] >= '0' && s[0] <= '9') || s[0] == '-');
        };
        auto is_r = [](const string& s) { return s.size() == 1 && s[0] >= 'a' && s[0] <= 'd'; };
        auto& [op, p0, p1] = prg.emplace_back();
        stringstream ss(line);
        string s_op;
        CHECK(ss >> s_op);
        string s_p0;
        CHECK(ss >> s_p0);
        string s_p1;
        if (s_op == "cpy") {
            CHECK(ss >> s_p1);
            if (is_i(s_p0)) {
                op = OP_CPY_IR;
                p0 = atoi(s_p0.c_str());
            } else {
                CHECK(is_r(s_p0));
                op = OP_CPY_RR;
                p0 = s_p0[0] - 'a';
            }
            CHECK(is_r(s_p1));
            p1 = s_p1[0] - 'a';
        } else if (s_op == "inc") {
            CHECK(is_r(s_p0));
            op = OP_INC;
            p0 = s_p0[0] - 'a';
        } else if (s_op == "dec") {
            CHECK(is_r(s_p0));
            op = OP_DEC;
            p0 = s_p0[0] - 'a';
        } else if (s_op == "jnz") {
            CHECK(ss >> s_p1);
            if (is_i(s_p0)) {
                p0 = atoi(s_p0.c_str());
                if (is_i(s_p1)) {
                    op = OP_JNZ_II;
                    p1 = atoi(s_p1.c_str());
                } else {
                    CHECK(is_r(s_p1));
                    op = OP_JNZ_IR;
                    p1 = s_p1[0] - 'a';
                }
            } else {
                CHECK(is_r(s_p0));
                p0 = s_p0[0] - 'a';
                if (is_i(s_p1)) {
                    op = OP_JNZ_RI;
                    p1 = atoi(s_p1.c_str());
                } else {
                    CHECK(is_r(s_p1));
                    op = OP_JNZ_RR;
                    p1 = s_p1[0] - 'a';
                }
            }
        } else {
            CHECK(s_op == "out");
            if (is_i(s_p0)) {
                op = OP_OUT_I;
                p0 = atoi(s_p0.c_str());
            } else {
                CHECK(is_r(s_p0));
                op = OP_OUT_R;
                p0 = s_p0[0] - 'a';
            }
        }
    }

    // Common
    auto check = [&](int a) {
        array<int, 4> regs{a};
        int psize = prg.size();
        int pc = 0;
        int out_count = 32;
        int next = 0;
        while (pc >= 0 && pc < psize) {
            const auto& [op, p0, p1] = prg[pc];
            switch (op) {
            case OP_CPY_IR:
                regs[p1] = p0;
                break;
            case OP_CPY_RR:
                regs[p1] = regs[p0];
                break;
            case OP_INC:
                ++regs[p0];
                break;
            case OP_DEC:
                --regs[p0];
                break;
            case OP_JNZ_II:
                if (p0) {
                    pc += p1;
                    continue;
                }
                break;
            case OP_JNZ_IR:
                if (p0) {
                    pc += regs[p1];
                    continue;
                }
                break;
            case OP_JNZ_RI:
                if (regs[p0]) {
                    pc += p1;
                    continue;
                }
                break;
            case OP_JNZ_RR:
                if (regs[p0]) {
                    pc += regs[p1];
                    continue;
                }
                break;
            case OP_OUT_I:
                if (p0 != next) return false;
                if (!--out_count) return true;
                next ^= 1;
                break;
            case OP_OUT_R:
                if (regs[p0] != next) return false;
                if (!--out_count) return true;
                next ^= 1;
                break;
            default:
                CHECK(false);
            }
            ++pc;
        }
        return false;
    };

    // Solve part 1
    int part1 = 0;
    while (!check(part1)) ++part1;

    // Output answers
    println("Part 1: {}", part1);
    println("Part 2: <click>");

    return 0;
}
