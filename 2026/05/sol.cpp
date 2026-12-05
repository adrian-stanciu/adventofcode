#include <bits/stdc++.h>

#include "parser.hpp"

using namespace std;

struct Append {
    Append(string_view what)
    : power{static_cast<long>(pow(10l, what.size()))}
    , what{str2num(what)}
    {}

    auto operator()(long n) const
    {
        return n * power + what;
    }

private:
    long power;
    long what;
};

struct Mul {
    Mul(string_view multiplier)
    : multiplier{str2num(multiplier)}
    {}

    auto operator()(long n) const
    {
        return n * multiplier;
    }

private:
    long multiplier;
};

struct Div {
    Div(string_view divisor)
    : divisor{str2num(divisor)}
    {}

    auto operator()(long n) const
    {
        return n / divisor;
    }

private:
    long divisor;
};

struct Replace {
    Replace(string_view what, string_view with)
    : what{what}
    , with{with}
    {}

    auto operator()(long n) const
    {
        auto s = to_string(n);
        string_view sv{s};

        string replaced;
        while (true) {
            auto pos = sv.find(what);
            if (pos == sv.npos) {
                replaced.append(sv);
                break;
            }

            replaced.append(sv.substr(0, pos));
            sv.remove_prefix(pos + what.size());
            replaced.append(with);
        }

        return str2num(replaced);
    }

private:
    string_view what;
    string_view with;
};

struct Octal {
    auto operator()(long n) const
    {
        auto oct = 0l;

        for (auto power = 1l; n; n /= 8, power *= 10)
            oct += power * (n % 8);

        return oct;
    }
};

struct RemoveLSD {
    auto operator()(long n) const
    {
        return n / 10;
    }
};

using Op = variant<Append, Mul, Div, Replace, Octal, RemoveLSD>;

Op parse(string_view sv)
{
    if (sv[0] == '*')
        return Mul{sv.substr(1)};

    if (sv[0] == '/')
        return Div{sv.substr(1)};

    if (sv == "oct")
        return Octal{};

    if (sv == "bksp")
        return RemoveLSD{};

    static constexpr string_view ReplaceDelim = "->";
    if (auto pos = sv.find(ReplaceDelim); pos != sv.npos)
        return Replace(sv.substr(0, pos), sv.substr(pos + ReplaceDelim.size()));

    return Append{sv};
}

void solve1(const vector<Op>& ops, long curr_val, set<long>& uniq_vals, int depth)
{
    if (depth == 3)
        return;

    for (auto op : ops) {
        auto next_val = visit([&](const auto& _) { return _(curr_val); }, op);
        uniq_vals.insert(next_val);
        solve1(ops, next_val, uniq_vals, depth + 1);
    }
}

auto solve1(const vector<Op>& ops)
{
    auto curr_val = 0l;

    set<long> uniq_vals;
    uniq_vals.insert(0);

    solve1(ops, curr_val, uniq_vals, 0);

    return accumulate(begin(uniq_vals), end(uniq_vals), 0l);
}

void solve2(const vector<Op>& ops, const vector<long>& curr_vals, set<long>& uniq_vals)
{
    vector<long> next_vals;

    for (auto op : ops)
        for (auto curr_val : curr_vals)
            if (auto next_val = visit([&](const auto& _) { return _(curr_val); }, op);
                next_val < 10'000 && !uniq_vals.contains(next_val)) {
                uniq_vals.insert(next_val);
                next_vals.push_back(next_val);
            }

    if (!next_vals.empty())
        solve2(ops, next_vals, uniq_vals);
}

auto solve2(const vector<Op>& ops)
{
    vector<long> curr_vals;
    curr_vals.push_back(0);

    set<long> uniq_vals;
    uniq_vals.insert(0);

    solve2(ops, curr_vals, uniq_vals);

    return accumulate(begin(uniq_vals), end(uniq_vals), 0l);
}

int main()
{
    vector<Op> ops;

    string s;
    getline(cin, s);
    for (auto sv : split(s, ' '))
        ops.push_back(parse(sv.substr(1, sv.size() - 2)));

    cout << solve1(ops) << '\n';
    cout << solve2(ops) << '\n';

    return 0;
}

