#include <bits/stdc++.h>

using namespace std;

static constexpr array<pair<int, int>, 4> Dirs{
    {{-1, 0}, {0, -1}, {1, 0}, {0, 1}}
};

auto cost_of(char trace)
{
    switch (trace) {
    case '|':
        return 2;
    case '-':
        return 3;
    case 'F':
        return 5;
    case '7':
        return 7;
    case 'L':
        return 11;
    case 'J':
        return 13;
    }

    return 0;
}

auto cost_of(const vector<string>& grid)
{
    auto cost = 0l;

    for (auto r = 0l; r < ssize(grid); ++r)
        for (auto c = 0l; c < ssize(grid[0]); ++c)
            cost += cost_of(grid[r][c]) * (1 + r + 1000 * c);

    return cost;
}

vector<pair<int, int>> dirs_of(char trace)
{
    switch (trace) {
    case '|':
        return {{-1, 0}, {1, 0}};
    case '-':
        return {{0, -1}, {0, 1}};
    case 'F':
        return {{1, 0}, {0, 1}};
    case '7':
        return {{1, 0}, {0, -1}};
    case 'L':
        return {{-1, 0}, {0, 1}};
    case 'J':
        return {{-1, 0}, {0, -1}};
    }

    return {};
}

auto goes_to(char trace, int dr, int dc)
{
    auto dirs = dirs_of(trace);
    return find(begin(dirs), end(dirs), make_pair(dr, dc)) != end(dirs);
}

optional<char> find_trace_at(const vector<string>& grid, int r, int c)
{
    auto n = ssize(grid);
    auto m = ssize(grid[0]);

    auto trace_at = [&](auto r, auto c) {
        if (r < 0 || r == n)
            return '#';
        if (c < 0 || c == m)
            return '#';

        return grid[r][c];
    };

    auto trace_to = [](const auto& open_dirs) -> optional<char> {
        for (auto trace : {'|', '-', 'F', '7', 'L', 'J'}) {
            auto match = true;

            for (auto i = 0; i < ssize(Dirs); ++i) {
                auto [dr, dc] = Dirs[i];
                if (goes_to(trace, dr, dc) != open_dirs[i]) {
                    match = false;
                    break;
                }
            }

            if (match)
                return trace;
        }

        return {};
    };

    array<bool, ssize(Dirs)> open_dirs{};
    array<bool, ssize(Dirs)> closed_dirs{};
    for (auto i = 0; i < ssize(Dirs); ++i) {
        auto [dr, dc] = Dirs[i];

        auto nei_trace = trace_at(r + dr, c + dc);
        if (nei_trace == '.')
            continue;

        open_dirs[i] = goes_to(nei_trace, -dr, -dc);
        closed_dirs[i] = !open_dirs[i];
    }

    if (count(begin(open_dirs), end(open_dirs), true) == 2)
        return trace_to(open_dirs);

    if (count(begin(closed_dirs), end(closed_dirs), true) == 2) {
        for (auto& dir : closed_dirs)
            dir = !dir;
        return trace_to(closed_dirs);
    }

    return {};
}

auto solve1(vector<string>& grid)
{
    auto n = ssize(grid);
    auto m = ssize(grid[0]);

    while (true) {
        auto changed = false;

        for (auto r = 0; r < n; ++r)
            for (auto c = 0; c < m; ++c)
                if (grid[r][c] == '.')
                    if (auto trace_opt = find_trace_at(grid, r, c); trace_opt) {
                        grid[r][c] = *trace_opt;
                        changed = true;
                    }

        if (!changed)
            return cost_of(grid);
    }
}

auto follow_trace(const vector<string>& grid, int sr, int sc, int dr, int dc)
{
    auto r = sr + dr;
    auto c = sc + dc;

    auto len = 1;

    while (r != sr || c != sc) {
        if (grid[r][c] == '.')
            return make_tuple(len, r, c);

        ++len;

        if (grid[r][c] == 'F') {
            swap(dr, dc);
            dr *= -1;
            dc *= -1;
        }

        if (grid[r][c] == '7')
            swap(dr, dc);

        if (grid[r][c] == 'L')
            swap(dr, dc);

        if (grid[r][c] == 'J') {
            swap(dr, dc);
            dr *= -1;
            dc *= -1;
        }

        r += dr;
        c += dc;
    }

    return make_tuple(len, sr, sc);
}

optional<long> bt(vector<string> grid, int num_traces)
{
    auto n = ssize(grid);
    auto m = ssize(grid[0]);

    auto trace_at = [&](auto r, auto c) {
        if (r < 0 || r == n)
            return '#';
        if (c < 0 || c == m)
            return '#';

        return grid[r][c];
    };

    auto fits = [&](auto r, auto c, auto trace) {
        for (auto [dr, dc] : Dirs) {
            auto nei_trace = trace_at(r + dr, c + dc);
            if (nei_trace == '.')
                continue;

            if (goes_to(trace, dr, dc) != goes_to(nei_trace, -dr, -dc))
                return false;
        }

        return true;
    };

    auto is_valid = [&](auto r, auto c, auto trace) {
        if (!fits(r, c, trace))
            return false;

        auto dirs = dirs_of(trace);

        auto [len0, r0, c0] = follow_trace(grid, r, c, dirs[0].first, dirs[0].second);
        if (r0 == r && c0 == c)
            return len0 == num_traces;

        auto [len1, r1, c1] = follow_trace(grid, r, c, dirs[1].first, dirs[1].second);
        if (r1 == r0 && c1 == c0)
            return len0 + len1 == num_traces;

        return true;
    };

    while (true) {
        vector<tuple<int, int, string>> cells;

        for (auto r = 0; r < n; ++r)
            for (auto c = 0; c < m; ++c)
                if (grid[r][c] == '.') {
                    string candidates;

                    for (auto trace : {'|', '-', 'F', '7', 'L', 'J'})
                        if (is_valid(r, c, trace))
                            candidates.push_back(trace);

                    if (candidates.empty())
                        return {};

                    cells.emplace_back(r, c, move(candidates));
                }

        if (cells.empty())
            return cost_of(grid);

        auto changed = false;
        for (const auto& [r, c, candidates] : cells)
            if (ssize(candidates) == 1) {
                if (!is_valid(r, c, candidates[0]))
                    return {};

                grid[r][c] = candidates[0];
                changed = true;
            }

        if (!changed) {
            const auto& [r, c, candidates] = *min_element(begin(cells), end(cells),
                [](const auto& lhs, const auto& rhs) {
                    return ssize(get<2>(lhs)) < ssize(get<2>(rhs));
                });

            for (auto trace : candidates) {
                grid[r][c] = trace;
                if (auto sol = bt(grid, num_traces); sol)
                    return sol;
            }

            return {};
        }
    }
}

auto solve2(vector<string>& grid)
{
    auto num_obstructions = 0;
    for (const auto& row : grid)
        num_obstructions += count(begin(row), end(row), '#');

    auto num_traces = ssize(grid) * ssize(grid[0]) - num_obstructions;

    return bt(grid, num_traces).value_or(-1);
}

int main()
{
    vector<string> grid;

    string row;
    while (getline(cin, row))
        grid.push_back(move(row));

    cout << solve1(grid) << '\n';
    cout << solve2(grid) << '\n';

    return 0;
}

