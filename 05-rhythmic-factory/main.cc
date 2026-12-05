#include <algorithm>
#include <functional>
#include <iostream>
#include <limits>
#include <print>
#include <ranges>
#include <unordered_map>

#include "util.h"

using namespace std;

auto parse(string s) -> function<i64(i64)> {
    auto xs = ints<i64>(s);
    if (xs.size() == 2) {
        return [a = string(1, xs[0] + '0'), b = string(1, xs[1] + '0')](i64 x) -> i64 {
            return stol(dave::replace(to_string(x), a, b));
        };
    } else if (s.contains('/')) {
        return [a = xs[0]](i64 x) -> i64 { return x / a; };
    } else if (s.contains('*')) {
        return [a = xs[0]](i64 x) -> i64 { return x * a; };
    } else if (s.contains("[bksp]")) {
        return [](i64 x) -> i64 { return x / 10; };
    } else if (s.contains("[oct]")) {
        return [](i64 x) -> i64 { return stol(format("{:o}", x)); };
    } else {
        return [a = xs[0]](i64 x) -> i64 { return x * 10 + a; };
    }
    return identity{};
}

i64 push(i64 limit, const auto& ops) {
    unordered_set<i64> seen{ 0 };
    auto keys = ops | vs::keys | rs::to<vector>();
    deque<pair<i64, i64>> queue{ { 0, 0 } };
    while (queue.size()) {
        const auto& [pushes, value] = pop(queue);
        for (auto key : keys) {
            if (i64 nvalue = ops.at(key)(value); !seen.contains(nvalue) && nvalue < 10000) {
                seen.insert(nvalue);
                if (pushes + 1 != limit) queue.emplace_back(pushes + 1, nvalue);
            }
        }
    }
    return rs::fold_left(seen, 0, plus{});
}

int main(int argc, char* argv[]) {
    auto ops = vs::zip(vs::iota(0l), split(read(cin), " ") | vs::transform(parse)) | rs::to<unordered_map>();
    println("Part1: {}", push(3, ops));
    println("Part2: {}", push(numeric_limits<i64>::max(), ops));
    return 0;
}
