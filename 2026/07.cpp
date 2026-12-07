/*
 * Problem 7, Advent of Code 2026
 * Danjel McGougan
 */

#include <charconv>
#include <compare>
#include <cstdint>
#include <cstdlib>
#include <format>
#include <fstream>
#include <iostream>
#include <numeric>
#include <optional>
#include <print>
#include <source_location>
#include <string>
#include <string_view>
#include <system_error>
#include <tuple>
#include <type_traits>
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

// Type-safe sscanf
template <typename... Args>
static bool scan(string_view s, string_view fmt, Args&... args)
{
    // Split the pattern into literal parts around the {} captures
    vector<string_view> lits;
    for (size_t p, start = 0;; start = p + 2) {
        p = fmt.find("{}", start);
        lits.emplace_back(fmt.substr(start, p == string_view::npos ? p : p - start));
        if (p == string_view::npos) break;
    }
    CHECK(lits.size() == sizeof...(Args) + 1);
    if (!s.starts_with(lits[0])) return false;
    size_t pos = lits[0].size();
    size_t idx = 0;

    auto store = [](string_view f, auto& out) -> bool {
        using T = remove_cvref_t<decltype(out)>;
        if constexpr (is_same_v<T, string> || is_same_v<T, string_view>) {
            out = T(f);
            return true;
        } else if constexpr (is_same_v<T, char>) {
            if (f.size() != 1) return false;
            out = f[0];
            return true;
        } else {
            static_assert(is_arithmetic_v<T>, "scan: unsupported argument type");
            while (!f.empty() && f[0] == ' ') f.remove_prefix(1);
            if (!f.empty() && f[0] == '+') f.remove_prefix(1);
            auto [ptr, ec] = from_chars(f.data(), f.data() + f.size(), out);
            return ec == errc{} && ptr == f.data() + f.size();
        }
    };
    auto capture = [&](auto& out) -> bool {
        string_view lit = lits[++idx];
        bool last = idx + 1 == lits.size();
        size_t end;
        if (last) {
            // The last literal must end the string
            if (!s.substr(pos).ends_with(lit)) return false;
            end = s.size() - lit.size();
        } else {
            CHECK(!lit.empty());  // Adjacent {}{} is ambiguous
            end = s.find(lit, pos);
            if (end == string_view::npos) return false;
        }
        if (end < pos || !store(s.substr(pos, end - pos), out)) return false;
        pos = end + lit.size();
        return true;
    };
    return (capture(args) && ...) && pos == s.size();
}

// Class to hold a rational number
template <typename T = int>
struct rational_t
{
    template <typename I>
    using wider_t = conditional_t<
        is_signed_v<I>,
        conditional_t<sizeof(I) == 1,
                      int16_t,
                      conditional_t<sizeof(I) == 2,
                                    int32_t,
                                    conditional_t<sizeof(I) == 4, int64_t, __int128>>>,
        conditional_t<sizeof(I) == 1,
                      uint16_t,
                      conditional_t<sizeof(I) == 2,
                                    uint32_t,
                                    conditional_t<sizeof(I) == 4, uint64_t, unsigned __int128>>>>;
    T num = 0;
    T den = 1;

    rational_t() = default;
    rational_t(T n) : num(n), den(1) { }
    rational_t(T n, T d) : num(n), den(d)
    {
        CHECK(d != 0);
        if (den < 0) {
            den = -den;
            num = -num;
        }
        T g = std::gcd(num, den);
        num /= g;
        den /= g;
    }

    bool is_zero() const { return num == 0; }

    rational_t operator+(const rational_t& o) const
    {
        T n = num * o.den + o.num * den;
        T d = den * o.den;
        return rational_t(n, d);
    }
    rational_t operator-(const rational_t& o) const
    {
        T n = num * o.den - o.num * den;
        T d = den * o.den;
        return rational_t(n, d);
    }
    rational_t operator*(const rational_t& o) const
    {
        T n = num * o.num;
        T d = den * o.den;
        return rational_t(n, d);
    }
    rational_t operator/(const rational_t& o) const
    {
        CHECK(!o.is_zero());
        T n = num * o.den;
        T d = den * o.num;
        return rational_t(n, d);
    }
    rational_t operator-() const { return rational_t(-num, den); }
    auto operator<=>(const rational_t& o) const
    {
        return wider_t<T>(num) * o.den <=> wider<T>(o.num) * den;
    }
    bool operator==(const rational_t& o) const = default;
};

template <typename T>
vector<optional<T>> solve_partial(vector<vector<T>> mat)
{
    size_t M = mat.size();
    CHECK(M > 0);
    size_t N = mat[0].size() - 1;  // unknowns
    for (const auto& v : mat) CHECK(v.size() == N + 1);

    // Gauss-Jordan
    vector<size_t> pivot_col;
    size_t r = 0;
    for (size_t c = 0; c < N && r < M; ++c) {
        size_t p = r;
        while (p < M && mat[p][c] == T(0)) ++p;
        if (p == M) continue;
        swap(mat[r], mat[p]);
        T inv = T(1) / mat[r][c];
        for (size_t j = c; j <= N; ++j) mat[r][j] = mat[r][j] * inv;
        for (size_t i = 0; i < M; ++i) {
            if (i == r || mat[i][c] == T(0)) continue;
            T f = mat[i][c];
            for (size_t j = c; j <= N; ++j) mat[i][j] = mat[i][j] - mat[r][j] * f;
        }
        pivot_col.push_back(c);
        ++r;
    }

    // Mon-zero means contradiction
    for (size_t i = r; i < M; ++i) CHECK(mat[i][N] == T(0));

    // Remaining unknowns returned as nullopt
    vector<optional<T>> x(N);
    for (size_t i = 0; i < r; ++i) {
        bool determined = true;
        for (size_t j = pivot_col[i] + 1; j < N; ++j) {
            if (mat[i][j] != T(0)) {
                determined = false;
                break;
            }
        }
        if (determined) x[pivot_col[i]] = mat[i][N];
    }

    return x;
}

int main(int argc, char* argv[])
{
    // Get input stream
    ifstream file;
    istream& in = (argc > 1 ? (file.open(argv[1]), file) : cin);
    CHECK(in);

    // Parse input
    size_t var_ix = 0;
    unordered_map<string, size_t> var;
    auto get_var = [&](const string& name) {
        auto [it, inserted] = var.try_emplace(name, var_ix);
        if (inserted) ++var_ix;
        return it->second;
    };
    using rational = rational_t<long long>;
    vector<tuple<size_t, size_t, rational>> coef;
    vector<rational> rhs;
    size_t eq_ix = 0;
    for (string line; getline(in, line); eq_ix += 2) {
        if (line.contains(" is at ")) {
            string A;
            int x, y;
            CHECK(scan(line, "{} is at {},{}", A, x, y));
            // Ax = x
            coef.push_back({eq_ix, get_var(A + "x"), 1});
            rhs.push_back(x);
            // Ay = y
            coef.push_back({eq_ix + 1, get_var(A + "y"), 1});
            rhs.push_back(y);
        } else if (line.contains(" from ")) {
            string A, B;
            int dx, dy;
            CHECK(scan(line, "{} is {},{} from {}", A, dx, dy, B));
            // Ax - Bx = dx
            coef.push_back({eq_ix, get_var(A + "x"), 1});
            coef.push_back({eq_ix, get_var(B + "x"), -1});
            rhs.push_back(dx);
            // Ay - By = dy
            coef.push_back({eq_ix + 1, get_var(A + "y"), 1});
            coef.push_back({eq_ix + 1, get_var(B + "y"), -1});
            rhs.push_back(dy);
        } else {
            string A, B, C;
            CHECK(scan(line, "{} is between {} and {}", A, B, C));
            // 2Ax - Bx - Cx = 0
            coef.push_back({eq_ix, get_var(A + "x"), 2});
            coef.push_back({eq_ix, get_var(B + "x"), -1});
            coef.push_back({eq_ix, get_var(C + "x"), -1});
            rhs.push_back(0);
            // 2Ay - By - Cy = 0
            coef.push_back({eq_ix + 1, get_var(A + "y"), 2});
            coef.push_back({eq_ix + 1, get_var(B + "y"), -1});
            coef.push_back({eq_ix + 1, get_var(C + "y"), -1});
            rhs.push_back(0);
        }
    }
    CHECK(eq_ix == rhs.size());

    // Build the linear equations
    vector<vector<rational>> m(eq_ix, vector<rational>(var_ix + 1));
    for (auto [row, col, c] : coef) {
        m[row][col] = c;
    }
    for (size_t i = 0; i < rhs.size(); ++i) {
        m[i][var_ix] = rhs[i];
    }
    auto sol = solve_partial(m);
    auto pos = [&](const string& name) {
        auto ix = var.find(name + "x"), iy = var.find(name + "y");
        CHECK(ix != var.end() && iy != var.end());
        const auto& x = sol[ix->second];
        const auto& y = sol[iy->second];
        CHECK(x && x->den == 1 && y && y->den == 1);
        return format("{},{}", x->num, y->num);
    };

    // Output answers
    println("Part 1: {}", pos("SHOVEL"));
    println("Part 2: {}", pos("X"));

    return 0;
}
