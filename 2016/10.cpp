/*
 * Problem 10, Advent of Code 2016
 * Danjel McGougan
 */

#include <charconv>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <print>
#include <set>
#include <source_location>
#include <string>
#include <string_view>
#include <unordered_map>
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

static int parse_int(string_view s)
{
    int value = 0;
    from_chars(s.data(), s.data() + s.size(), value);
    return value;
}

// Split a string based on the specified separator
static vector<string_view> split(string_view s, char sep)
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
    struct dst_t
    {
        char type;
        int num;
    };
    vector<pair<int, int>> assign;
    unordered_map<int, pair<dst_t, dst_t>> bot_spec;
    for (string line; getline(in, line);) {
        if (line.starts_with("value")) {
            auto s = split(line, ' ');
            CHECK(s.size() == 6);
            assign.emplace_back(parse_int(s[1]), parse_int(s[5]));
        } else {
            CHECK(line.starts_with("bot"));
            auto s = split(line, ' ');
            CHECK(s.size() == 12);
            bot_spec.try_emplace(parse_int(s[1]),
                                 dst_t{s[5] == "bot" ? 'b' : 'o', parse_int(s[6])},
                                 dst_t{s[10] == "bot" ? 'b' : 'o', parse_int(s[11])});
        }
    }
    CHECK(!assign.empty());

    // Solve both parts
    int part1 = -1;
    int part2 = 1;
    {
        unordered_map<int, set<int>> bot;

        // Prepopulate the bot hash
        bot.reserve(bot_spec.size());
        for (const auto& [bnum, _] : bot_spec) {
            bot.emplace(bnum, set<int>{});
        }

        // Assign chips
        for (const auto& [value, bnum] : assign) {
            auto& v = bot[bnum];
            CHECK(v.size() < 2);
            v.insert(value);
        }

        // Run simulation until we find our needed information
        int p2_done = 0;
        while (part1 == -1 || p2_done != 7) {
            for (auto& [bnum, values] : bot) {
                // Only process bots holding two chips
                if (values.size() != 2) continue;
                if (values.contains(17) && values.contains(61)) {
                    // Found a bot holding chips 17 and 61
                    part1 = bnum;
                }

                // Get bot specs
                auto it = bot_spec.find(bnum);
                CHECK(it != bot_spec.end());
                const auto& [low, high] = it->second;

                // Forward the chips to the right destinations
                int vlow = *values.begin();
                int vhigh = *values.rbegin();
                if (low.type == 'b') {
                    // Give to another bot
                    auto it_low = bot.find(low.num);
                    CHECK(it_low != bot.end());
                    it_low->second.insert(vlow);
                    CHECK(it_low->second.size() <= 2);
                } else if (low.num <= 2 && !(p2_done & (1 << low.num))) {
                    // Output bin 0, 1 or 2
                    part2 *= vlow;
                    p2_done |= (1 << low.num);
                }
                if (high.type == 'b') {
                    // Give to another bot
                    auto it_high = bot.find(high.num);
                    CHECK(it_high != bot.end());
                    it_high->second.insert(vhigh);
                    CHECK(it_high->second.size() <= 2);
                } else if (high.num <= 2 && !(p2_done & (1 << high.num))) {
                    // Output bin 0, 1 or 2
                    part2 *= vhigh;
                    p2_done |= (1 << high.num);
                }

                // Bot is now empty handed
                values.clear();
            }
        }
    }

    // Output answers
    println("Part 1: {}", part1);
    println("Part 2: {}", part2);

    return 0;
}
