#include <algorithm>
#include <cmath>
#include <iostream>
#include <ranges>
#include <unordered_map>
#include <unordered_set>

#include "util.h"

using namespace std;

constexpr array<pos, 3> verify{ { { 30, 47 }, { 59, 29 }, { 35, 56 } } };
constexpr pos get_offset(plane<i64> pl) { return verify.front() - pl.find_first(1); }

bool is_correct(plane<i64> pl) {
    auto pred = [&, offset = get_offset(pl)](i64 i) { return verify[i] == pl.find_first(i + 1) + offset; };
    return rs::all_of(vs::iota(1ul, verify.size()), pred);
}

array<plane<i64>, 4> mirrors(plane<i64> pl) {
    return { pl, plane<i64>(pl).mirror(), plane<i64>(pl).ymirror(), plane<i64>(pl).double_mirror() };
}

plane<i64> correct_orientation(plane<i64> input) {
    for (size_t u = 0; u < 4; ++u) {
        for (auto pl : mirrors(input.rotate_right())) {
            if (is_correct(pl)) return pl;
        }
    }
    return input;
}

bool non_zero(i64 value) { return value != 0; }

plane<i64> init(i64 len) { return plane<i64>(len, len, 0); }

plane<i64> build(auto connections) {
    array<unordered_set<i64>, 5> buckets;
    for (const auto &[x, con] : connections) { buckets[con.size()].insert(x); }

    auto pl = init(sqrt(connections.size()));
    pl.apply([&](i64 x, i64 y, i64 &value) {
        auto neighbours = pl.get(pl.neighbours(pos{ x, y }));
        auto should_keep = [&](i64 potential) {
            auto pred = [&](i64 neighbour) { return connections[neighbour].contains(potential); };
            return rs::all_of(neighbours | vs::filter(non_zero), pred);
        };
        value = (buckets[neighbours.size()] | vs::filter(should_keep)).front();
        buckets[neighbours.size()].erase(value);
    });
    return pl;
}

auto parse(string s) -> pair<i64, vector<i64>> {
    auto xs = ints<i64>(dave::replace(s, "-", " "));
    return { xs[0], { xs.begin() + 1, xs.end() } };
}

auto connections(istream &is) {
    unordered_map<i64, unordered_set<i64>> result;
    for (const auto &[x, ys] : read_lines(is) | vs::transform(parse)) {
        for (auto y : ys) {
            result[x].insert(y);
            result[y].insert(x);
        }
    }
    return result;
}

string part2(pos p) { return format("{},{}", dave::y(p), dave::x(p)); }

int main(int argc, char *argv[]) {
    plane<i64> pl = correct_orientation(build(connections(cin)));
    println("Part1: {}", pl.get(pl.middle()).value_or(-1));
    println("Part2: {}", part2(pl.find_first(2026) + get_offset(pl)));
    return 0;
}
