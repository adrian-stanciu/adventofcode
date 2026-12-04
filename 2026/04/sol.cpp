#include <bits/stdc++.h>

using namespace std;

auto is_possible(const string& s, int len)
{
    auto n = ssize(s);

    for (auto i = 0; i < len; ++i) {
        set<char> chars;
        for (auto j = i; j < n; j += len)
            chars.emplace(s[j]);

        if (ssize(chars) > 2)
            return false;
        if (ssize(chars) == 2 && !chars.contains('?'))
            return false;
    }

    return true;
}

auto solve(const string& s)
{
    auto n = ssize(s);

    for (auto len = 1; len <= n; ++len)
        if (is_possible(s, len))
            return len;

    assert(false);
}

auto solve1(const vector<string>& v)
{
    auto sum = 0;

    for (const auto& s : v)
        sum += solve(s);

    return sum;
}

auto solve2(const vector<string>& v)
{
    auto n = 0l;
    for (const auto& s : v)
        n += ssize(s);

    string merged_s;
    merged_s.reserve(n);

    for (const auto& s : v)
        merged_s += s;

    return solve(merged_s);
}

int main()
{
    vector<string> v;

    string s;
    while (getline(cin, s))
        v.emplace_back(move(s));

    cout << solve1(v) << '\n';
    cout << solve2(v) << '\n';

    return 0;
}

