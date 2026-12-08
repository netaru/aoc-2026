#include <cmath>
#include <iostream>
#include <print>
#include <ranges>

#include "util.h"

using namespace std;

struct solver {
    string seed;
    vector<i64> xs;

    solver(string s) : seed(split(split(s, "\n")[0])[1]), xs(ints<i64>(s)) {}

    i64 triangle(i64 n) { return (n * (n + 1) / 2); }

    i64 calculate_n(i64 offset) {
        i64 n = floor(sqrt(offset * 2) - 0.5) - 1;
        while (triangle(n) < offset) { ++n; }
        return n;
    }

    i64 previous_index(i64 i) {
        i64 offset = i - seed.size(), n = calculate_n(offset), tn = triangle(n);
        return n + (tn - offset);
    }

    i64 index(i64 i) {
        while (i > seed.size()) { i = previous_index(i); }
        return i - 1;
    }

    string password(i64 offset = 0) {
        i64 from = xs[0] + offset, to = from + xs[1];
        return vs::iota(from, to) | vs::transform([this](i64 i) { return seed[index(i)]; }) | rs::to<string>();
    }
};

int main(int argc, char *argv[]) {
    solver s(read(cin));
    println("Part1: {}", s.password());
    println("Part2: {}", s.password(100000000000000));
    return 0;
}
