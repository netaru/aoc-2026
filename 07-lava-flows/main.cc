#include <iostream>
#include <print>
#include <ranges>
#include <unordered_map>

#include "util.h"

using namespace std;

using point = complex<double>;

bool non_zero(pair<string, double> entry) { return entry.second != 0; }

struct equation {
    point sum;
    unordered_map<string, double> variables;

    equation(point p, unordered_map<string, double> dep) : sum(p), variables(dep) {}

    bool contains(string name) { return variables.contains(name) && variables[name] != 0; }

    string next() {
        auto [name, coef] = (variables | vs::filter(non_zero)).front();
        normalise(coef);
        return name;
    }

    void normalise(double coef) {
        if (coef != 1) {
            sum /= coef;
            for (const auto name : variables | vs::keys) { variables[name] /= coef; }
        }
    }

    void reduce(equation &other, string name) {
        if (double coef = variables[name]; coef != 0) {
            sum -= other.sum * coef;
            for (const auto key : other.variables | vs::keys) { variables[key] -= other.variables[key] * coef; }
        }
    }
};

auto parse(string s) {
    auto ss = split(s);
    point sum = point{ 0, 0 };
    if (auto xs = ints<double>(s); xs.size() == 2) { sum = { xs[0], xs[1] }; }

    unordered_map<string, double> variables{ { ss[0], 1 } };
    if (s.contains("from")) {
        variables[ss[4]] = -1;
    } else if (s.contains("between")) {
        variables[ss[3]] = -0.5;
        variables[ss[5]] = -0.5;
    }
    return equation{ sum, variables };
}

auto index_to_sum(const auto &equations) {
    return [&](auto p) -> pair<string, point> { return { p.first, equations[p.second].sum }; };
}

auto eliminate(vector<equation> &&equations) {
    vector<pair<string, i64>> variables;
    for (auto [i, eq] : vs::zip(vs::iota(0), equations)) {
        string name = eq.next();
        for (equation &eq2 : equations) {
            if (&eq != &eq2 && eq2.contains(name)) { eq2.reduce(eq, name); }
        }
        variables.emplace_back(name, i);
    }
    return variables | vs::transform(index_to_sum(equations)) | rs::to<unordered_map>();
}

string aoc_fmt(point p) { return format("{},{}", p.real(), p.imag()); }

int main(int argc, char *argv[]) {
    auto variables = eliminate(read_lines(cin) | vs::transform(parse) | rs::to<vector>());
    println("Part1: {}", aoc_fmt(variables["SHOVEL"]));
    println("Part2: {}", aoc_fmt(variables["X"]));
    return 0;
}
