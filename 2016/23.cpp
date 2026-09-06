/*
 * Problem 23, Advent of Code 2016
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
        OP_CPY_II,
        OP_CPY_IR,
        OP_CPY_RI,
        OP_CPY_RR,
        OP_INC,
        OP_DEC,
        OP_JNZ_II,
        OP_JNZ_IR,
        OP_JNZ_RI,
        OP_JNZ_RR,
        OP_TGL,
    };
    vector<tuple<op_t, int, int>> prg_init;
    for (string line; getline(in, line);) {
        auto is_i = [](const string& s) {
            return !s.empty() && ((s[0] >= '0' && s[0] <= '9') || s[0] == '-');
        };
        auto is_r = [](const string& s) { return s.size() == 1 && s[0] >= 'a' && s[0] <= 'd'; };
        auto& [op, p0, p1] = prg_init.emplace_back();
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
            CHECK(s_op == "tgl");
            CHECK(is_r(s_p0));
            op = OP_TGL;
            p0 = s_p0[0] - 'a';
        }
    }

    // Common
    auto run = [](vector<tuple<op_t, int, int>>& prg, array<int, 4>& regs) {
        constexpr op_t tgl_map[] = {
            OP_JNZ_II,
            OP_JNZ_IR,
            OP_JNZ_RI,
            OP_JNZ_RR,
            OP_DEC,
            OP_INC,
            OP_CPY_II,
            OP_CPY_IR,
            OP_CPY_RI,
            OP_CPY_RR,
            OP_INC,
        };
        int psize = prg.size();
        int pc = 0;
        while (pc >= 0 && pc < psize) {
            const auto& [op, p0, p1] = prg[pc];
            switch (op) {
            case OP_CPY_II:
                break;
            case OP_CPY_IR:
                regs[p1] = p0;
                break;
            case OP_CPY_RI:
                break;
            case OP_CPY_RR:
                // Optimize cpy/inc/dec/jnz/dec/jnz loop into multiply
                if (pc + 5 < psize && get<0>(prg[pc + 1]) == OP_INC &&
                    get<0>(prg[pc + 2]) == OP_DEC && get<0>(prg[pc + 3]) == OP_JNZ_RI &&
                    get<2>(prg[pc + 3]) == -2 && get<0>(prg[pc + 4]) == OP_DEC &&
                    get<0>(prg[pc + 5]) == OP_JNZ_RI && get<2>(prg[pc + 5]) == -5 &&
                    get<1>(prg[pc + 2]) == p1 && get<1>(prg[pc + 3]) == p1 &&
                    get<1>(prg[pc + 5]) == get<1>(prg[pc + 4]) && p1 != get<1>(prg[pc + 1]) &&
                    p1 != get<1>(prg[pc + 4]) && get<1>(prg[pc + 1]) != get<1>(prg[pc + 4]) &&
                    regs[p0] > 0 && regs[get<1>(prg[pc + 4])] > 0)
                {
                    regs[get<1>(prg[pc + 1])] += regs[p0] * regs[get<1>(prg[pc + 4])];
                    regs[p1] = 0;
                    regs[get<1>(prg[pc + 4])] = 0;
                    pc += 6;
                    continue;
                }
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
            case OP_TGL: {
                int p = pc + regs[p0];
                if (p >= 0 && p < psize) {
                    get<0>(prg[p]) = tgl_map[get<0>(prg[p])];
                }
                break;
            }
            default:
                CHECK(false);
            }
            ++pc;
        }
        return regs[0];
    };

    // Solve part 1
    int part1 = 0;
    {
        auto prg = prg_init;
        array<int, 4> regs{7};
        run(prg, regs);
        part1 = regs[0];
    }

    // Solve part 2
    int part2 = 0;
    {
        auto prg = prg_init;
        array<int, 4> regs{12};
        run(prg, regs);
        part2 = regs[0];
    }

    // Output answers
    println("Part 1: {}", part1);
    println("Part 2: {}", part2);

    return 0;
}
