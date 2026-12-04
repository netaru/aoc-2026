#include <functional>
#include <iostream>
#include <print>
#include <ranges>

#include "util.h"

using namespace std;

constexpr size_t distance(size_t current, size_t target) {
    if (current < target) return target - current;
    return "roygbv"sv.size() + target - current;
}

auto run(string s) {
    auto fn = [pos = 0](char c) mutable {
        size_t npos = "roygbv"sv.find(c), result = distance(pos, npos);
        pos = npos;
        return result;
    };
    return rs::fold_left(s | vs::transform(fn), 0, plus{});
}

int main(int argc, char *argv[]) {
    string program(read_lines(cin)[0]);
    auto cmp = [sv = "rvbgyo"sv](char lhs, char rhs) { return sv.find(lhs) < sv.find(rhs); };
    println("Part1: {}", run(program));
    println("Part2: {}", run(dave::sort(program, cmp)));
    return 0;
}
