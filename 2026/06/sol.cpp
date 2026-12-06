#include <bits/stdc++.h>

#include "parser.hpp"

using namespace std;

using Graph = unordered_map<int, vector<int>>;

auto compute_dist(const Graph& g, int u)
{
    unordered_map<int, int> dist;
    dist[u] = 0;

    queue<int> q;
    q.push(u);

    while (!q.empty()) {
        auto u = q.front();
        q.pop();

        auto d = dist[u];

        for (auto v : g.at(u))
            if (!dist.contains(v)) {
                dist[v] = d + 1;
                q.push(v);
            }
    }

    return dist;
}

auto solve(const Graph& g)
{
    const auto n = static_cast<int>(sqrt(ssize(g)));

    vector<int> corners;
    for (const auto& [id, adj] : g)
        if (ssize(adj) == 2)
            corners.push_back(id);
    assert(ssize(corners) == 4);

    auto tl_corner = corners[0];
    auto dist_from_tl = compute_dist(g, tl_corner);

    auto tr_corner = [&]() {
        for (auto corner : corners)
            if (dist_from_tl[corner] == n - 1)
                return corner;
        assert(false);
    }();
    auto dist_from_tr = compute_dist(g, tr_corner);

    // dist_from_tl = row + col
    // dist_from_tr = row + (n - 1 - col)

    auto compute_row = [&](auto id) {
        // dist_from_tl + dist_from_tr = 2 * row + (n - 1)
        return (dist_from_tl[id] + dist_from_tr[id] - (n - 1)) / 2;
    };
    auto compute_col = [&](auto id) {
        // dist_from_tl - dist_from_tr = 2 * col - (n - 1)
        return (dist_from_tl[id] - dist_from_tr[id] + (n - 1)) / 2;
    };

    struct Point {
        int x;
        int y;
    };

    unordered_map<int, Point> grid_pos;
    for (const auto& [id, _] : g) {
        grid_pos[id] = Point{
            .x = compute_col(id),
            .y = compute_row(id)
        };
        if (grid_pos[id].x == n / 2 && grid_pos[id].y == n / 2)
            cout << id << '\n';
    }

    struct Anchor {
        int id;
        Point p;
    };

    static constexpr array Anchors{
        Anchor{.id = 1, .p = Point{.x = 47, .y = 30}},
        Anchor{.id = 2, .p = Point{.x = 29, .y = 59}},
        Anchor{.id = 3, .p = Point{.x = 56, .y = 35}}
    };

    auto orient = [](auto p, auto x_sign, auto y_sign, auto swap_axes) {
        p.x *= x_sign;
        p.y *= y_sign;
        if (swap_axes)
            swap(p.x, p.y);
        return p;
    };

    for (auto x_sign : {-1, 1})
        for (auto y_sign : {-1, 1})
            for (auto swap_axes : {false, true}) {
                auto [x, y] = orient(grid_pos[Anchors[0].id], x_sign, y_sign, swap_axes);

                auto dx = Anchors[0].p.x - x;
                auto dy = Anchors[0].p.y - y;

                if (all_of(next(begin(Anchors)), end(Anchors), [&](const auto &anchor) {
                    auto [x, y] = orient(grid_pos[anchor.id], x_sign, y_sign, swap_axes);
                    return anchor.p.x - x == dx && anchor.p.y - y == dy;
                })) {
                    auto [x, y] = orient(grid_pos[2026], x_sign, y_sign, swap_axes);
                    cout << x + dx << ',' << y + dy << '\n';
                }
            }
}

int main()
{
    Graph g;

    string s;
    while (getline(cin, s)) {
        const string_view sv{s};

        auto u = static_cast<int>(str2num(sv));

        for (auto v_sv : split(sv.substr(sv.find('-') + 1), ',')) {
            auto v = static_cast<int>(str2num(v_sv));

            g[u].push_back(v);
            g[v].push_back(u);
        }
    }

    solve(g);

    return 0;
}

