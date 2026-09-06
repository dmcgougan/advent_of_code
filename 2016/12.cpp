/*
 * Problem 12, Advent of Code 2016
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
        OP_CPY_R,
        OP_CPY_I,
        OP_INC,
        OP_DEC,
        OP_JNZ_R,
        OP_JNZ_I,
    };
    vector<tuple<op_t, int, int>> prg;
    for (string line; getline(in, line);) {
        auto& [op, p0, p1] = prg.emplace_back();
        stringstream ss(line);
        string s_op;
        CHECK(ss >> s_op);
        string s_p0;
        CHECK(ss >> s_p0);
        string s_p1;
        if (s_op == "cpy") {
            CHECK(ss >> s_p1);
            if ((s_p0[0] >= '0' && s_p0[0] <= '9') || s_p0[0] == '-') {
                op = OP_CPY_I;
                p0 = atoi(s_p0.c_str());
            } else {
                CHECK(s_p0.size() == 1 && s_p0[0] >= 'a' && s_p0[0] <= 'd');
                op = OP_CPY_R;
                p0 = s_p0[0] - 'a';
            }
            CHECK(s_p1.size() == 1 && s_p1[0] >= 'a' && s_p1[0] <= 'd');
            p1 = s_p1[0] - 'a';
        } else if (s_op == "inc") {
            CHECK(s_p0.size() == 1 && s_p0[0] >= 'a' && s_p0[0] <= 'd');
            op = OP_INC;
            p0 = s_p0[0] - 'a';
        } else if (s_op == "dec") {
            CHECK(s_p0.size() == 1 && s_p0[0] >= 'a' && s_p0[0] <= 'd');
            op = OP_DEC;
            p0 = s_p0[0] - 'a';
        } else {
            CHECK(s_op == "jnz");
            CHECK(ss >> s_p1);
            if ((s_p0[0] >= '0' && s_p0[0] <= '9') || s_p0[0] == '-') {
                op = OP_JNZ_I;
                p0 = atoi(s_p0.c_str());
            } else {
                CHECK(s_p0.size() == 1 && s_p0[0] >= 'a' && s_p0[0] <= 'd');
                op = OP_JNZ_R;
                p0 = s_p0[0] - 'a';
            }
            CHECK((s_p1[0] >= '0' && s_p1[0] <= '9') || s_p1[0] == '-');
            p1 = atoi(s_p1.c_str());
        }
    }
    int psize = prg.size();

    // Common
    auto run = [&](int reg_c) {
        array<int, 4> regs{0, 0, reg_c, 0};
        int pc = 0;
        while (pc >= 0 && pc < psize) {
            const auto& [op, p0, p1] = prg[pc];
            switch (op) {
            case OP_CPY_I:
                regs[p1] = p0;
                break;
            case OP_CPY_R:
                regs[p1] = regs[p0];
                break;
            case OP_INC:
                ++regs[p0];
                break;
            case OP_DEC:
                --regs[p0];
                break;
            case OP_JNZ_I:
                if (p0) {
                    pc += p1;
                    continue;
                }
                break;
            case OP_JNZ_R:
                if (regs[p0]) {
                    pc += p1;
                    continue;
                }
                break;
            default:
                CHECK(false);
            }
            ++pc;
        }
        return regs[0];
    };

    // Solve part 1
    int part1 = run(0);

    // Solve part 2
    int part2 = run(1);

    // Output answers
    println("Part 1: {}", part1);
    println("Part 2: {}", part2);

    return 0;
}
