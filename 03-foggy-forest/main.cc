#include <algorithm>
#include <complex>
#include <functional>
#include <iostream>
#include <print>
#include <ranges>

#include "util.h"

using namespace std;

bool is_square(const auto &trees, const pos &current, pos delta) {
    for (pos npos = current + delta; npos != current; delta = clockwise(delta), npos += delta) {
        if (!trees.contains(npos)) return false;
    }
    return true;
}

template <int part>
auto count_squares(const auto &trees, const pos &current) {
    auto change_origin = [&current](const pos &p) { return p - current; };
    auto predicate = [&trees, &current](const pos &p) {
        return dave::x(p) >= 1 && (dave::y(p) == 0 || (part == 2 && dave::y(p) > 0)) && is_square(trees, current, p);
    };
    return rs::count_if(trees | vs::transform(change_origin), predicate);
}

template <int part>
auto count_squares(const auto &trees) {
    return rs::fold_left(
            trees | vs::transform([&trees](const auto &p) { return count_squares<part>(trees, p); }), 0, plus{});
}

int main(int argc, char *argv[]) {
    auto trees = plane(cin).find('#') | rs::to<unordered_set>();
    println("Part1: {}", count_squares<1>(trees));
    println("Part2: {}", count_squares<2>(trees));
    return 0;
}
