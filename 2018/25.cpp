/*
 * Problem 25, Advent of Code 2018
 * Danjel McGougan
 */

#include <array>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <print>
#include <source_location>
#include <sstream>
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

// Disjoint Set Union
// https://cp-algorithms.com/data_structures/disjoint_set_union.html
class dsu_t
{
public:
    explicit dsu_t(int n) : parent(n), sz(n, 1), sets(n)
    {
        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }
    }

    // Get the representative (root) of the set that x belongs to
    int find(int x)
    {
        if (x == parent[x]) return x;
        // Flatten the tree while searching
        return (parent[x] = find(parent[x]));
    }

    // Merge sets a and b
    bool merge(int a, int b)
    {
        a = find(a);
        b = find(b);
        if (a == b) return false;
        if (sz[a] < sz[b]) swap(a, b);
        parent[b] = a;
        sz[a] += sz[b];
        --sets;
        return true;
    }

    // Get the size of the set that x belongs to
    int size(int x) { return sz[find(x)]; }

    // Get the number of disjoint sets
    int count() const { return sets; }

private:
    vector<int> parent;
    vector<int> sz;
    int sets;
};

int main(int argc, char* argv[])
{
    // Get input stream
    ifstream file;
    istream& in = (argc > 1 ? (file.open(argv[1]), file) : cin);
    CHECK(in);

    // Parse input
    vector<array<int, 4>> points;
    for (string line; getline(in, line);) {
        stringstream ss(line);
        for (int& c : points.emplace_back()) {
            CHECK(ss >> c);
            ss.ignore(1);
        }
    }
    int psize = points.size();

    // Solve part 1
    int part1 = 0;
    {
        dsu_t dsu(psize);
        for (int i = 0; i < psize; ++i) {
            for (int j = i + 1; j < psize; ++j) {
                int dist = 0;
                for (int k = 0; k < 4; ++k) {
                    dist += abs(points[i][k] - points[j][k]);
                }
                if (dist <= 3) dsu.merge(i, j);
            }
        }
        part1 = dsu.count();
    }

    // Output answers
    println("Part 1: {}", part1);
    println("Part 2: <click>");

    return 0;
}
