#include <bits/stdc++.h>

using namespace std;

auto solve1(const vector<string>& grid)
{
    auto n = ssize(grid);
    auto m = ssize(grid[0]);

    auto cnt = 0;

    for (auto tl_r = 0; tl_r < n; ++tl_r)
            for (auto tl_c = 0; tl_c < m; ++tl_c) {
                if (grid[tl_r][tl_c] == '.')
                    continue;

                for (auto br_r = tl_r + 1; br_r < n; ++br_r) {
                    auto br_c = tl_c + (br_r - tl_r);
                    if (br_c >= m)
                        break;

                    if (grid[br_r][br_c] == '.')
                        continue;

                    if (grid[tl_r][br_c] == '.' || grid[br_r][tl_c] == '.')
                        continue;

                    ++cnt;
                }
            }

    return cnt;
}

auto solve2(const vector<string>& grid)
{
    auto n = ssize(grid);
    auto m = ssize(grid[0]);

    auto cnt = 0;

    for (auto tl_r = 0; tl_r < n; ++tl_r)
            for (auto tl_c = 0; tl_c < m; ++tl_c) {
                if (grid[tl_r][tl_c] == '.')
                    continue;

                for (auto tr_r = tl_r; tr_r < n; ++tr_r)
                    for (auto tr_c = tl_c + 1; tr_c < m; ++tr_c) {
                        if (grid[tr_r][tr_c] == '.')
                            continue;

                        auto dr = tr_r - tl_r;
                        auto dc = tr_c - tl_c;

                        auto br_r = tr_r + dc;
                        if (br_r < 0 || br_r >= n)
                            continue;
                        auto br_c = tr_c - dr;
                        if (br_c < 0 || br_c >= m)
                            continue;
                        if (grid[br_r][br_c] == '.')
                            continue;

                        auto bl_r = br_r - dr;
                        if (bl_r < 0 || bl_r >= n)
                            continue;
                        auto bl_c = br_c - dc;
                        if (bl_c < 0 || bl_c >= m)
                            continue;
                        if (grid[bl_r][bl_c] == '.')
                            continue;

                        ++cnt;
                    }
            }

    return cnt;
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

