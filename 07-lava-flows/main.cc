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

    bool contains(string name) { return variables.contains(name); }

    string next() {
        auto vs = variables | vs::filter(non_zero) | rs::to<vector>();
        normalise(vs[0].second);
        return vs[0].first;
    }

    void normalise(double x) {
        sum /= x;
        for (const auto name : variables | vs::keys) { variables[name] /= x; }
    }

    void reduce(equation &other, string name) {
        double coef = variables[name];
        sum -= other.sum * coef;
        for (const auto key : other.variables | vs::keys) { variables[key] -= other.variables[key] * coef; }
    }
};

equation parse(string s) {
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

vector<equation> eliminate(vector<equation> &&equations) {
    for (equation &eq : equations) {
        string name = eq.next();
        for (equation &eq2 : equations) {
            if (&eq != &eq2 && eq2.contains(name)) { eq2.reduce(eq, name); }
        }
    }
    return equations;
}

pair<string, point> get_variable(equation &eq) { return { eq.next(), eq.sum }; }

string aoc_fmt(point p) { return format("{},{}", p.real(), p.imag()); }

int main(int argc, char *argv[]) {
    auto variables = eliminate(read_lines(cin) | vs::transform(parse) | rs::to<vector>()) |
                     vs::transform(get_variable) | rs::to<unordered_map>();
    println("Part1: {}", aoc_fmt(variables["SHOVEL"]));
    println("Part2: {}", aoc_fmt(variables["X"]));
    return 0;
}
