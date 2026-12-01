#include <functional>
#include <iostream>
#include <print>
#include <ranges>

#include "util.h"

using namespace std;

auto frequencies(auto values) {
    return dave::sort(values) | vs::chunk_by(equal_to{}) |
           dave::map([](auto chunk) -> pair<i64, i64> { return { chunk[0], rs::size(chunk) }; }) |
           rs::to<vector>();
}

auto sort_shed(auto values) {
    auto comp = [](auto lhs, auto rhs) { return lhs.second < rhs.second; };
    return dave::sort(frequencies(values), comp) | vs::keys | rs::to<vector>();
}

int main(int argc, char *argv[]) {
    auto xs = sort_shed(read<i64>(cin));
    println("Part1: {}", rs::fold_left(xs | vs::reverse | vs::take(3), 1, multiplies{}));
    println("Part2: {}", rs::fold_left(xs | vs::take(3), 1, multiplies{}));
    return 0;
}
