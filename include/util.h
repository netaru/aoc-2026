#pragma once

#include <algorithm>
#include <cctype>
#include <charconv>
#include <complex>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <format>
#include <functional>
#include <generator>
#include <istream>
#include <iterator>
#include <optional>
#include <print>
#include <ranges>
#include <string>
#include <string_view>
#include <system_error>
#include <type_traits>
#include <unordered_map>
#include <unordered_set>
#include <vector>

using u8 = uint8_t;
using i8 = int8_t;
using u16 = uint16_t;
using i16 = int16_t;
using u32 = uint32_t;
using i32 = int32_t;
using u64 = uint64_t;
using i64 = int64_t;

namespace rs = std::ranges;
namespace vs = std::views;

template <typename T = char>
auto read(std::istream &is) {
    if constexpr (std::is_same_v<T, char>) {
        return std::string{ std::istreambuf_iterator<T>(is), {} };
    } else {
        return std::vector<T>{ std::istream_iterator<T>(is), {} };
    }
}

inline std::vector<std::string> read_lines(std::istream &is) {
    std::string line;
    std::vector<std::string> lines;
    while (std::getline(is, line)) { lines.push_back(line); }
    return lines;
}

template <typename T = int>
std::vector<T> ints(std::string_view sv) {
    std::vector<T> result;

    std::function<int(int)> end_func = isdigit;

    if constexpr (std::is_same_v<T, double> or std::is_same_v<T, float>) {
        end_func = [](int ch) -> int { return isdigit(ch) or (char) ch == '.'; };
    }

    size_t ind = 0;
    while (true) {
        auto iter = std::find_if(sv.begin() + ind, sv.end(), isdigit);
        auto end = std::find_if_not(iter, sv.end(), end_func);
        if (iter == sv.end()) break;
        if (iter != sv.begin() and *(iter - 1) == '-') { iter--; }
        std::string_view digits = sv.substr(iter - sv.begin(), end - iter);
        if (T value; std::from_chars(digits.data(), digits.data() + digits.size(), value).ec == std::errc{}) {
            result.push_back(value);
        }
        ind = end - sv.begin();
    }
    return result;
}

inline std::string_view ltrim(std::string_view sv, std::function<int(int)> fn = ::isspace) {
    return sv.substr(std::find_if_not(sv.begin(), sv.end(), fn) - sv.begin());
}

inline std::string_view rtrim(std::string_view sv, std::function<int(int)> fn = ::isspace) {
    return sv.substr(0, sv.size() - (std::find_if_not(sv.rbegin(), sv.rend(), fn) - sv.rbegin()));
}

inline std::string_view trim(std::string_view sv) { return rtrim(ltrim(sv)); }

template <typename T = std::string>
std::vector<T> split(std::string_view sv, std::string_view delimiter = " ") {
    std::vector<T> result;
    for (const auto word : vs::split(sv, delimiter)) {
        std::string_view view = trim(std::string_view{ word });
        if (view.size()) {
            if constexpr (std::is_same_v<T, std::string>) {
                result.emplace_back(view);
            } else {
                if (T value; std::from_chars(view.data(), view.data() + view.size(), value).ec == std::errc{}) {
                    result.push_back(value);
                }
            }
        }
    }
    return result;
}
template <typename T>
std::string join(const T &, std::string_view = " ");

namespace std {
template <typename T>
inline std::string to_string(const std::complex<T> &p) {
    return std::format("[{}, {}]", p.real(), p.imag());
}

inline std::string to_string(const std::vector<char> &vec) { return std::string{ vec.begin(), vec.end() }; }

template <typename T>
inline std::string to_string(const std::vector<T> &vec) {
    return join(vec, ", ");
}
}

template <typename T>
inline std::string join(T begin, T end, std::string_view delimiter = " ") {
    using type = std::iterator_traits<decltype(begin)>::value_type;
    std::string result;
    bool added = false;
    for (; begin != end; begin++) {
        if (added) result += delimiter;
        if constexpr (std::is_same_v<type, std::string>) {
            result += *begin;
        } else {
            using std::to_string;
            result += to_string(*begin);
        }
        added = true;
    }
    return result;
}

template <typename T>
std::string join(const T &values, std::string_view delimiter) {
    return join(values.cbegin(), values.cend(), delimiter);
}

struct pos3 {
    i64 x, y, z;

    pos3(i64 _x, i64 _y, i64 _z) : x(_x), y(_y), z(_z) {}
    pos3(auto v) : pos3(v[0], v[1], v[2]) {}

    size_t euclidean_distance(const pos3 &other) const {
        return sqrt(powl(x - other.x, 2) + powl(y - other.y, 2) + powl(z - other.z, 2));
    }

    std::string as_string() const { return std::format("pos3 [x: {}, y: {}, z: {}]", x, y, z); }
};

struct edge {
    size_t i, j, weight;
    edge(size_t _i, size_t _j, size_t _weight) : i(_i), j(_j), weight(_weight) {}

    std::string as_string() const { return std::format("edge [i: {}, j: {}, weight: {}]", i, j, weight); }
};

inline bool operator<(const edge &lhs, const edge &rhs) { return lhs.weight < rhs.weight; }
inline bool operator>(const edge &lhs, const edge &rhs) { return !operator<(lhs, rhs); }

using pos = std::complex<i64>;
using history = std::unordered_set<pos>;
using poses = history;
using dhistory = std::unordered_set<std::pair<pos, pos>>;

namespace dave {
const pos N{ 0, -1 }, E{ 1, 0 }, S{ 0, 1 }, W{ -1, 0 };
const pos NE{ 1, -1 }, NW{ -1, -1 }, SW{ -1, 1 }, SE{ 1, 1 };
const std::unordered_map<char, pos> __char_to_pos{ { '^', N }, { '<', W }, { '>', E }, { 'v', S },
                                                   { 'U', N }, { 'L', W }, { 'R', E }, { 'D', S } };

inline pos char_to_pos(char c) {
    if (__char_to_pos.contains(c)) { return __char_to_pos.at(c); }
    return { 0, 0 };
}

inline pos to_pos(std::span<i64> v) { return { v[0], v[1] }; }
inline i64 x(pos p) { return p.real(); }
inline i64 y(pos p) { return p.imag(); }
};

const std::array<pos, 4> cardinal{ dave::N, dave::E, dave::S, dave::W };
const std::array<pos, 4> ordinal{ dave::NE, dave::NW, dave::SW, dave::SE };

constexpr int manhattan(const pos &lhs, const pos &rhs) {
    return std::abs(lhs.real() - rhs.real()) + std::abs(lhs.imag() - rhs.imag());
}

constexpr std::vector<pos> add(pos p, const auto &vec) {
    std::vector<pos> result(vec.size());
    for (size_t u = 0; u < vec.size(); u++) { result[u] = p + vec[u]; }
    return result;
}

constexpr std::vector<pos> concat_dirs() {
    std::vector<pos> result;
    result.insert(result.end(), cardinal.begin(), cardinal.end());
    result.insert(result.end(), ordinal.begin(), ordinal.end());
    return result;
}
const std::vector<pos> compass = concat_dirs();

constexpr pos clockwise(pos p) { return pos{ -p.imag(), p.real() }; }
constexpr pos cclockwise(pos p) { return pos{ p.imag(), -p.real() }; }

template <>
struct std::hash<pos> {
    std::size_t operator()(const pos &p) const {
        return std::hash<i64>()(p.real()) ^ (std::hash<i64>()(p.imag()) << 1);
    }
};

template <>
struct std::hash<std::pair<pos, pos>> {
    std::size_t operator()(const std::pair<pos, pos> &v) const {
        return std::hash<int64_t>()(v.first.real()) ^ (std::hash<int64_t>()(v.first.imag()) << 1) ^
               std::hash<int64_t>()(v.second.real() << 2) ^ (std::hash<int64_t>()(v.second.imag()) << 3);
    }
};

struct union_find {
    size_t count;
    std::vector<size_t> id, sz;

    union_find(size_t sz) : count(sz), id(vs::iota(0ul, sz) | rs::to<std::vector>()), sz(sz, 1) {}

    size_t find(size_t obj) {
        size_t root = obj;
        while (root != id[root]) root = id[root];
        while (obj != root) {
            size_t newobj = id[obj];
            id[obj] = root;
            obj = newobj;
        }
        return root;
    }

    size_t merge(size_t x, size_t y) {
        size_t root1 = find(x), root2 = find(y);
        if (root1 == root2) return count;
        if (sz[root1] < sz[root2]) {
            id[root1] = root2;
            sz[root2] += sz[root1];
            sz[root1] = 0;
        } else {
            id[root2] = root1;
            sz[root1] += sz[root2];
            sz[root2] = 0;
        }
        return --count;
    }

    bool connected(size_t x, size_t y) { return find(x) == find(y); }

    size_t size() { return count; }
};

template <typename T = char>
struct plane {
    using row_t = std::vector<T>;
    using data_t = std::vector<row_t>;
    data_t data;

    plane() {}
    plane(const plane<T> &other) : data(other.data) {}
    plane(const data_t &other) : data(other) {}
    plane(std::istream &is) : data(build(read_lines(is))) {}
    plane(std::string_view s) : data(build(split(s, "\n"))) {}
    plane(size_t x, size_t y, T v) : data(y, row_t(x, v)) {}

    data_t build(std::vector<std::string> lines) {
        data_t result;
        for (auto line : lines) {
            row_t vec;
            if constexpr (std::is_same_v<T, std::string>) {
                vec = split(line);
            } else {
                for (auto ch : line) {
                    if constexpr (std::is_same_v<T, char>) {
                        vec.push_back(ch);
                    } else {
                        vec.push_back(static_cast<T>(ch - '0'));
                    }
                }
            }
            result.push_back(vec);
        }
        return result;
    }

    inline bool valid(i64 x, i64 y) const { return y >= 0 and y < data.size() and x >= 0 and x < data[y].size(); }

    bool valid(pos p) const { return valid(p.real(), p.imag()); }

    std::optional<T> get(pos p) const {
        if (valid(p)) return data[p.imag()][p.real()];
        return {};
    }

    std::vector<T> get(std::vector<pos> ps) const {
        return ps | vs::filter([this](pos p) { return valid(p); }) |
               vs::transform([this](pos p) { return data[p.imag()][p.real()]; }) | rs::to<std::vector>();
    }

    void add_row(auto row) { data.push_back({ row.cbegin(), row.cend() }); }
    std::vector<std::string> rows() { return split(as_string(), "\n"); }
    std::vector<std::string> columns() {
        std::vector<std::string> result;
        const auto r = rows();
        for (size_t x = 0; x < max_size(); ++x) {
            std::string column;
            for (size_t y = 0; y < r.size(); ++y) {
                if (valid(x, y)) column += r[y][x];
            }
            result.push_back(column);
        }
        return result;
    }

    plane &mirror() {
        auto xs = vs::iota(0u, max_size()) | vs::reverse;
        auto ys = vs::iota(0u, data.size());
        return ytransform(xs, ys);
    }

    plane &ymirror() {
        auto xs = vs::iota(0u, max_size());
        auto ys = vs::iota(0u, data.size()) | vs::reverse;
        return ytransform(xs, ys);
    }

    plane &double_mirror() {
        auto xs = vs::iota(0u, max_size()) | vs::reverse;
        auto ys = vs::iota(0u, data.size()) | vs::reverse;
        return ytransform(xs, ys);
    }

    plane &rotate_right() {
        auto xs = vs::iota(0u, max_size());
        auto ys = vs::iota(0u, data.size()) | vs::reverse;
        return transform(xs, ys);
    }

    plane &rotate_left() {
        auto xs = vs::iota(0u, max_size()) | vs::reverse;
        auto ys = vs::iota(0u, data.size());
        return transform(xs, ys);
    }

    plane &transpose() {
        auto xs = vs::iota(0u, max_size());
        auto ys = vs::iota(0u, data.size());
        return transform(xs, ys);
    }

    plane &rtranspose() {
        auto xs = vs::iota(0u, max_size()) | vs::reverse;
        auto ys = vs::iota(0u, data.size()) | vs::reverse;
        return transform(xs, ys);
    }

    void set(std::optional<pos> p, T v) {
        if (p.has_value()) set(p.value(), v);
    }
    void set(pos p, T v) {
        if (valid(p)) data[p.imag()][p.real()] = v;
    }
    void set(const auto &ps, T v) {
        rs::for_each(ps, [&](pos p) { set(p, v); });
    }
    void set(const std::vector<std::tuple<pos, T>> values) {
        for (const auto [p, value] : values) { set(p, value); }
    }

    void swap(pos p1, pos p2) {
        if (valid(p1) and valid(p2)) { std::swap(data[p1.imag()][p1.real()], data[p2.imag()][p2.real()]); }
    }

    void reset(T v) {
        for (i64 y = 0; y < data.size(); ++y) {
            for (i64 x = 0; x < data[y].size(); ++x) { data[y][x] = v; }
        }
    }

    std::string slice(pos p, pos d, size_t sz) const {
        std::string s;
        for (int i = 0; i < sz; ++i, p += d) {
            if (std::optional<T> value = get(p); value.has_value()) {
                if constexpr (std::is_same_v<T, char>) {
                    s += value.value();
                } else {
                    s += std::to_string(value.value());
                }
            }
        }
        return s;
    }

    std::vector<pos> neighbours(pos at) {
        return add(at, cardinal) | vs::filter([this](pos p) { return valid(p); }) | rs::to<std::vector>();
    }

    std::vector<pos> line(pos from, pos to) {
        std::vector<pos> result{ from };
        for (pos delta = from - to, at = from + delta; valid(at); at += delta) { result.push_back(at); }
        for (pos delta = to - from, at = from + delta; valid(at); at += delta) { result.push_back(at); }
        return result;
    }

    std::vector<pos> find(T v) const {
        std::vector<pos> result;
        result.reserve(data.size() * data[0].size());
        for (i64 y = 0; y < data.size(); ++y) {
            for (i64 x = 0; x < data[y].size(); ++x) {
                if (data[y][x] == v) result.emplace_back(x, y);
            }
        }
        return result;
    }

    pos find_first(T v) {
        poses result;
        for (i64 y = 0; y < data.size(); ++y) {
            for (i64 x = 0; x < data[y].size(); ++x) {
                if (data[y][x] == v) return pos{ x, y };
            }
        }
        return { -1, -1 };
    }

    std::unordered_set<T> values() {
        std::unordered_set<T> cs;
        for (i64 y = 0; y < data.size(); ++y) {
            for (i64 x = 0; x < data[y].size(); ++x) {
                auto p = pos{ x, y };
                cs.insert(get(p).value());
            }
        }
        return cs;
    }

    std::vector<pos> corners() {
        i64 mn = 0, mx = static_cast<i64>(data.size() - 1);
        return { { pos{ mn, mn }, pos{ mn, mx }, pos{ mx, mn }, pos{ mx, mx } } };
    }

    pos middle() {
        i64 my = static_cast<i64>(data.size()), mx = static_cast<i64>(data[0].size());
        return { mx / 2, my / 2 };
    }

    std::string as_string() { return join(data, "\n"); }

    inline size_t max_size() {
        return rs::max(data | vs::transform([](auto v) { return v.size(); }));
    }

    void apply(auto fn) {
        for (size_t y = 0; y < data.size(); ++y) {
            for (size_t x = 0; x < data[y].size(); ++x) { fn(x, y, data[y][x]); }
        }
    }

   private:
    inline plane<T> &transform(auto &xs, auto &ys) {
        data_t ndata;
        for (auto x : xs) {
            row_t nrow;
            for (auto y : ys) {
                if (valid(x, y)) nrow.push_back(data[y][x]);
            }
            ndata.push_back(nrow);
        }
        data = ndata;
        return *this;
    }

    inline plane<T> &ytransform(auto &xs, auto &ys) {
        data_t ndata;
        for (auto y : ys) {
            row_t nrow;
            for (auto x : xs) {
                if (valid(x, y)) nrow.push_back(data[y][x]);
            }
            ndata.push_back(nrow);
        }
        data = ndata;
        return *this;
    }
};

auto pop(auto &q) {
    auto p = q.front();
    q.pop_front();
    return p;
}

struct truth_table {
    std::unordered_map<size_t, std::vector<std::vector<bool>>> cache;

    std::vector<std::vector<bool>> operator()(size_t n) {
        if (cache.contains(n)) { return cache[n]; }
        std::vector<std::vector<bool>> tt;
        std::deque<std::vector<bool>> q{ std::vector{ false }, std::vector{ true } };
        while (!q.empty()) {
            std::vector<bool> current = pop(q);
            if (current.size() == n) {
                tt.push_back(current);
            } else {
                std::vector<bool> copy = current;
                copy.emplace_back(false);
                q.push_back(copy);
                current.emplace_back(true);
                q.push_back(current);
            }
        }
        return cache[n] = tt;
    }
};

namespace dave {

template <typename T>
T sort(T c) {
    rs::sort(c);
    return c;
}

auto sort(auto &c, auto comp = std::less()) {
    std::sort(c.begin(), c.end(), comp);
    return c;
}

auto sort(auto &&c, auto comp = std::less()) {
    std::sort(c.begin(), c.end(), comp);
    return c;
}

inline poses merge(poses lhs, poses rhs) {
    rs::copy(lhs, std::inserter(rhs, rhs.begin()));
    return rhs;
}

template <typename T>
inline std::vector<T> vmerge(std::vector<T> lhs, std::vector<T> rhs) {
    rs::copy(lhs, std::back_inserter(rhs));
    return rhs;
}

template <typename T>
constexpr std::vector<T> vplus(const std::vector<T> lhs, const std::vector<T> rhs) {
    return vs::zip_transform(std::plus<>(), lhs, rhs) | rs::to<std::vector>();
}

template <typename T>
constexpr std::vector<T> vminus(const std::vector<T> lhs, const std::vector<T> rhs) {
    return vs::zip_transform(std::minus<>(), lhs, rhs) | rs::to<std::vector>();
}

template <typename T>
constexpr std::vector<T> vmultiples(const std::vector<T> lhs, const std::vector<T> rhs) {
    return vs::zip_transform(std::multiplies<>(), lhs, rhs) | rs::to<std::vector>();
}

template <typename T>
constexpr std::vector<T> vdivides(const std::vector<T> lhs, const std::vector<T> rhs) {
    if (rs::count(rhs, 0) > 0) { return lhs; }
    return vs::zip_transform(std::divides<>(), lhs, rhs) | rs::to<std::vector>();
}

template <typename T>
constexpr std::vector<T> plus(const std::vector<T> lhs, const T rhs) {
    return lhs | vs::transform([&rhs](auto x) { return x + rhs; }) | rs::to<std::vector>();
}

template <typename T>
constexpr std::vector<T> minus(const std::vector<T> lhs, const T rhs) {
    return lhs | vs::transform([&rhs](auto x) { return x - rhs; }) | rs::to<std::vector>();
}

template <typename T>
constexpr std::vector<T> multiples(const std::vector<T> lhs, const T rhs) {
    return lhs | vs::transform([&rhs](auto x) { return x * rhs; }) | rs::to<std::vector>();
}

template <typename T>
constexpr std::vector<T> divides(const std::vector<T> lhs, const T rhs) {
    if (rhs == 0) { return lhs; }
    return lhs | vs::transform([&rhs](auto x) { return x / rhs; }) | rs::to<std::vector>();
}

inline std::string remove(std::string s, char c = '\n') {
    auto ret = rs::remove(s, c);
    s.erase(ret.begin(), ret.end());
    return s;
}

inline std::vector<size_t> first_combination(size_t sz) { return vs::iota(0ul, sz) | rs::to<std::vector>(); }

inline bool next_combination(auto &indices, size_t limit) {
    size_t n = indices.size();
    if (n == 1) {
        if (indices[0] < n) {
            indices[0]++;
            return true;
        }
        return false;
    }
    for (size_t i = 1; i <= n; ++i) {
        if (indices[n - i] < limit - i) {
            ++indices[n - i];
            for (size_t j = n - i + 1; j < n; ++j) { indices[j] = indices[j - 1] + 1; }
            return true;
        }
    }
    return false;
}

template <bool overlap = true>
inline size_t count_occurrences(std::string_view sv, std::string_view which) {
    size_t sz = 0;
    for (std::string_view::size_type n = 0; true; sz++) {
        if ((n = sv.find(which, n)) == std::string_view::npos) { break; }
        if constexpr (overlap) {
            n++;
        } else {
            n += which.size();
        }
    }
    return sz;
}

template <typename T>
inline T mod(T v, T m) {
    return ((v %= m) < 0) ? v + m : v;
}

inline std::string replace(std::string s, std::string_view from, std::string_view to) {
    for (std::string::size_type n = 0; true; n += from.size()) {
        if ((n = s.find(from, n)) == std::string::npos) { break; }
        s.replace(n, from.size(), to);
    }
    return s;
}

struct unique_pairs {
    size_t limit, i, j;

    unique_pairs(const auto &v) : limit(v.size()) {}

    std::generator<std::pair<size_t, size_t>> operator()() {
        for (i = 0; i < limit; ++i) {
            for (j = i + 1; j < limit; ++j) { co_yield { i, j }; }
        }
    }
};

inline constexpr vs::_Transform map;
};
