#include <algorithm>
#include <cmath>
#include <iostream>
#include <iterator>
#include <print>
#include <ranges>
#include <unordered_map>
#include <unordered_set>

#include "util.h"

using namespace std;

constexpr pos get_offset() { return { 26, 20 }; }

bool is_correct(plane<i64> pl) {
    array<pos, 3> verify{ { { 30, 47 }, { 59, 29 }, { 35, 56 } } };
    auto pred = [&](i64 i) { return verify[i] == pl.find_first(i + 1) + get_offset(); };
    return rs::all_of(vs::iota(1ul, verify.size()), pred);
}

array<plane<i64>, 4> mirrors(plane<i64> pl) { return { pl, pl.mirror(), pl.ymirror(), pl.double_mirror() }; }
plane<i64> correct_orentation(plane<i64> input) {
    while (true) {
        input = input.rotate_right();
        for (auto pl : mirrors(input)) {
            if (is_correct(pl)) return pl;
        }
    }
}

bool non_zero(i64 value) { return value != 0; }

plane<i64> init(i64 len) { return plane<i64>(len, len, 0); }
plane<i64> build(unordered_map<i64, unordered_set<i64>> connections) {
    array<unordered_set<i64>, 5> buckets;
    for (const auto &[x, con] : connections) { buckets[con.size()].insert(x); }
    plane<i64> pl = init(sqrt(connections.size()));
    pl.apply([&](i64 x, i64 y, i64 &value) {
        auto neighbours = pl.get(pl.neighbours(pos{ x, y }));
        auto should_keep = [&](i64 value) {
            auto pred = [&](i64 neighbour) { return connections[neighbour].contains(value); };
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

unordered_map<i64, unordered_set<i64>> connections(istream &is) {
    unordered_map<i64, unordered_set<i64>> result;
    for (const auto &[x, ys] : read_lines(is) | vs::transform(parse)) {
        copy(ys.begin(), ys.end(), inserter(result[x], result[x].begin()));
        for (auto y : ys) { result[y].insert(x); }
    }
    return result;
}

string part2_fmt(pos p) { return format("{},{}", dave::y(p), dave::x(p)); }

int main(int argc, char *argv[]) {
    plane<i64> pl = correct_orentation(build(connections(cin)));
    println("Part1: {}", pl.get(pl.middle()).value_or(-1));
    println("Part2: {}", part2_fmt(pl.find(2026).front() + get_offset()));
    return 0;
}
