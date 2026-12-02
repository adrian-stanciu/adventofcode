#include <bits/stdc++.h>

using namespace std;

static constexpr array pattern{'r', 'o', 'y', 'g', 'b', 'v'};

auto solve1(const string& prog)
{
    auto pos = 0l;

    for (auto instr : prog) {
        auto curr = pos % ssize(pattern);
        auto next = distance(begin(pattern), find(begin(pattern), end(pattern), instr));

        pos += next - curr;
        if (curr >= next)
            pos += ssize(pattern);
    }

    return pos;
}

auto solve2(const string& prog)
{
    array<int, ssize(pattern)> cnt{};

    for (auto instr : prog)
        ++cnt[distance(begin(pattern), find(begin(pattern), end(pattern), instr))];

    auto find_next = [&](auto curr) {
        if (cnt[curr] > 0)
            return curr;

        auto dec = [](auto idx) {
            return (idx - 1 + ssize(pattern)) % ssize(pattern);
        };

        for (auto next = dec(curr); next != curr; next = dec(next))
            if (cnt[next] > 0)
                return next;

        assert(false);
    };

    auto pos = 0l;

    while (any_of(begin(cnt), end(cnt), [](auto x) { return x > 0; })) {
        auto curr = pos % ssize(pattern);
        auto next = find_next(curr);

        pos += next - curr;
        if (curr >= next)
            pos += ssize(pattern);

        pos += (cnt[next] - 1) * ssize(pattern);
        cnt[next] = 0;
    }

    return pos;
}

int main()
{
    string prog;
    cin >> prog;

    cout << solve1(prog) << '\n';
    cout << solve2(prog) << '\n';

    return 0;
}

