/*
 * Problem 11, Advent of Code 2026
 * Danjel McGougan
 */

#include <algorithm>
#include <charconv>
#include <climits>
#include <cstdlib>
#include <format>
#include <fstream>
#include <iostream>
#include <iterator>
#include <map>
#include <print>
#include <source_location>
#include <string>
#include <string_view>
#include <system_error>
#include <utility>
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

template <typename T>
static T parse_int(string_view s)
{
    T value;
    int off = s.size() && s.data()[0] == '+' ? 1 : 0;
    auto [ptr, ec] = from_chars(s.data() + off, s.data() + s.size(), value);
    CHECK(ec == errc{} && ptr == s.data() + s.size());
    return value;
}

// Class that holds a set of integers by storing a sequence of ranges
class range_set
{
public:
    void insert(ll from, ll to)
    {
        CHECK(from <= to);
        from -= offset;
        to -= offset;
        auto it = ranges.upper_bound(from);
        if (it != ranges.begin()) {
            auto p = prev(it);
            if (p->second >= from || p->second + 1 == from) {
                from = p->first;
                to = max(to, p->second);
                it = ranges.erase(p);
            }
        }
        while (it != ranges.end() && (to >= it->first || to + 1 == it->first)) {
            to = max(to, it->second);
            it = ranges.erase(it);
        }
        ranges.emplace_hint(it, from, to);
    }

    void insert(ll v) { insert(v, v); }

    void remove(ll from, ll to)
    {
        CHECK(from <= to);
        from -= offset;
        to -= offset;
        auto it = ranges.upper_bound(from);
        if (it != ranges.begin()) {
            auto p = prev(it);
            if (p->second >= from) {
                ll end = p->second;
                if (p->first < from) {
                    p->second = from - 1;
                } else {
                    ranges.erase(p);
                }
                if (end > to) {
                    ranges.emplace_hint(it, to + 1, end);
                    return;
                }
            }
        }
        while (it != ranges.end() && it->first <= to) {
            ll end = it->second;
            it = ranges.erase(it);
            if (end > to) {
                ranges.emplace_hint(it, to + 1, end);
                return;
            }
        }
    }

    void remove(ll v) { remove(v, v); }

    bool contains(ll value) const
    {
        value -= offset;
        auto it = ranges.upper_bound(value);
        return it != ranges.begin() && prev(it)->second >= value;
    }

    string to_string() const
    {
        string s;
        for (const auto& [from, to] : ranges) {
            s += format("({},{})", from + offset, to + offset);
        }
        return s;
    }

    // Add all integers in another set (union)
    void insert(const range_set& other)
    {
        if (&other == this) return;
        for (auto [from, to] : other) {
            insert(from, to);
        }
    }

    // Remove all integers below v
    void remove_below(ll v)
    {
        v -= offset;
        auto it = ranges.lower_bound(v);
        if (it != ranges.begin() && prev(it)->second >= v) {
            ll end = prev(it)->second;
            ranges.erase(ranges.begin(), it);
            ranges.emplace_hint(it, v, end);
        } else {
            ranges.erase(ranges.begin(), it);
        }
    }

    // Remove all integers above v
    void remove_above(ll v)
    {
        v -= offset;
        ranges.erase(ranges.upper_bound(v), ranges.end());
        if (!ranges.empty() && ranges.rbegin()->second > v) {
            ranges.rbegin()->second = v;
        }
    }

    // Add delta to every integer in the set
    void shift(ll delta) { offset += delta; }

    // Negate every integer in the set
    void negate()
    {
        CHECK(offset != LLONG_MIN && (ranges.empty() || ranges.begin()->first != LLONG_MIN));
        map<ll, ll> neg;
        for (auto it = ranges.rbegin(); it != ranges.rend(); ++it) {
            neg.emplace_hint(neg.end(), -it->second, -it->first);
        }
        ranges = std::move(neg);
        offset = -offset;
    }

    // Iterator over the ranges, in ascending order, gives pairs (from, to)
    class const_iterator
    {
    public:
        pair<ll, ll> operator*() const { return {it->first + offset, it->second + offset}; }
        const_iterator& operator++()
        {
            ++it;
            return *this;
        }
        bool operator==(const const_iterator& o) const { return it == o.it; }

    private:
        friend class range_set;
        const_iterator(map<ll, ll>::const_iterator it, ll offset) : it(it), offset(offset) { }
        map<ll, ll>::const_iterator it;
        ll offset;
    };

    bool empty() const { return ranges.empty(); }
    size_t size() const { return ranges.size(); }
    pair<ll, ll> front() const { return *begin(); }
    pair<ll, ll> back() const
    {
        return {ranges.rbegin()->first + offset, ranges.rbegin()->second + offset};
    }
    const_iterator begin() const { return {ranges.begin(), offset}; }
    const_iterator end() const { return {ranges.end(), offset}; }

private:
    map<ll, ll> ranges;  // from -> to
    ll offset = 0;
};

int main(int argc, char* argv[])
{
    // Get input stream
    ifstream file;
    istream& in = (argc > 1 ? (file.open(argv[1]), file) : cin);
    CHECK(in);

    // Parse input
    enum op_t
    {
        OP_ADD,
        OP_ADD_LT,
        OP_ADD_GT,
        OP_SUB,
        OP_SUB_LT,
        OP_SUB_GT
    };
    struct instr_t
    {
        op_t op;
        ll lit;
        ll cond{};
    };
    vector<instr_t> prg;
    for (string line; getline(in, line);) {
        auto s = split(line);
        CHECK(s.size() >= 5);
        instr_t& instr = prg.emplace_back();
        if (line.contains("acc = acc +")) {
            instr.lit = parse_int<ll>(s[4]);
            if (line.contains("if acc")) {
                CHECK(s.size() == 9);
                instr.cond = parse_int<ll>(s[8]);
                instr.op = line.contains("<") ? OP_ADD_LT : OP_ADD_GT;
            } else {
                instr.op = OP_ADD;
            }
        } else {
            CHECK(line.contains("- acc"));
            instr.lit = parse_int<ll>(s[2]);
            if (line.contains("if acc")) {
                CHECK(s.size() == 9);
                instr.cond = parse_int<ll>(s[8]);
                instr.op = line.contains("<") ? OP_SUB_LT : OP_SUB_GT;
            } else {
                instr.op = OP_SUB;
            }
        }
    }
    CHECK(!prg.empty());

    // Solve part 1
    ll part1;
    {
        ll acc = 2026;
        for (const auto& [op, lit, cond] : prg) {
            switch (op) {
            case OP_ADD:
                acc += lit;
                break;
            case OP_ADD_LT:
                if (acc < cond) acc += lit;
                break;
            case OP_ADD_GT:
                if (acc > cond) acc += lit;
                break;
            case OP_SUB:
                acc = lit - acc;
                break;
            case OP_SUB_LT:
                if (acc < cond) acc = lit - acc;
                break;
            case OP_SUB_GT:
                if (acc > cond) acc = lit - acc;
                break;
            default:
                CHECK(false);
            }
        }
        part1 = acc;
    }

    // Solve part 2
    ll part2;
    {
        // Run the program backwards and keep track of possible values of acc
        range_set acc;
        acc.insert(2026);
        for (auto it = prg.rbegin(); it != prg.rend(); ++it) {
            auto [op, lit, cond] = *it;
            range_set tmp;
            switch (op) {
            case OP_ADD:
                acc.shift(-lit);
                break;
            case OP_ADD_LT:
                tmp = acc;
                acc.remove_below(cond);
                tmp.remove_above(lit + cond - 1);
                tmp.shift(-lit);
                acc.insert(tmp);
                break;
            case OP_ADD_GT:
                tmp = acc;
                acc.remove_above(cond);
                tmp.remove_below(lit + cond + 1);
                tmp.shift(-lit);
                acc.insert(tmp);
                break;
            case OP_SUB:
                acc.shift(-lit);
                acc.negate();
                break;
            case OP_SUB_LT:
                tmp = acc;
                acc.remove_below(cond);
                tmp.remove_below(lit - cond + 1);
                tmp.shift(-lit);
                tmp.negate();
                acc.insert(tmp);
                break;
            case OP_SUB_GT:
                tmp = acc;
                acc.remove_above(cond);
                tmp.remove_above(lit - cond - 1);
                tmp.shift(-lit);
                tmp.negate();
                acc.insert(tmp);
                break;
            default:
                CHECK(false);
            }
        }
        part2 = 0;
        for (const auto& [from, to] : acc) {
            part2 += to - from + 1;
        }
    }

    // Output answers
    println("Part 1: {}", part1);
    println("Part 2: {}", part2);

    return 0;
}
