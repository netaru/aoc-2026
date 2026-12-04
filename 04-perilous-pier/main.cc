#include <algorithm>
#include <iostream>
#include <print>
#include <ranges>
#include <unordered_set>

#include "util.h"

using namespace std;

constexpr bool is_valid(unordered_set<char> us) { return us.size() == 1 || (us.size() == 2 && us.contains('?')); }

bool validate(string_view barcode, size_t sz) {
    auto fn = [&](auto u) { return barcode | vs::drop(u) | vs::stride(sz) | rs::to<unordered_set>(); };
    return rs::all_of(vs::iota(0ul, sz) | dave::map(fn), is_valid);
}

i64 shortest(string_view barcode) {
    return *rs::find_if(vs::iota(1ul, barcode.size()), [&barcode](auto sz) { return validate(barcode, sz); });
}

int main(int argc, char *argv[]) {
    auto barcodes = read_lines(cin);
    println("Part1: {}", rs::fold_left(barcodes | dave::map(shortest), 0l, plus{}));
    println("Part2: {}", shortest(join(barcodes, "")));
    return 0;
}
