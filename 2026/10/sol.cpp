#include <bits/stdc++.h>

using namespace std;

using Grid = vector<string>;

static constexpr array<pair<int, int>, 4> Dirs{
    {{-1, 0}, {0, -1}, {1, 0}, {0, 1}}
};

auto bfs(const Grid& grid, int sr, int sc, char target)
{
    queue<pair<int, int>> q;
    q.emplace(sr, sc);

    vector<vector<int>> dist(ssize(grid), vector<int>(ssize(grid[0]), -1));
    dist[sr][sc] = 0;

    while (!q.empty()) {
        auto [r, c] = q.front();
        q.pop();

        if (grid[r][c] == target)
            return dist[r][c];

        auto nd = dist[r][c] + 1;

        for (auto [dr, dc] : Dirs) {
            auto nr = r + dr;
            auto nc = c + dc;

            if (grid[nr][nc] == '#')
                continue;

            if (dist[nr][nc] != -1)
                continue;

            q.emplace(nr, nc);
            dist[nr][nc] = nd;
        }
    }

    assert(false);
}

auto solve1(const Grid& grid)
{
    auto s = 0l;

    for (auto r = 0; r < ssize(grid); ++r)
        for (auto c = 0; c < ssize(grid[0]); ++c)
            if (grid[r][c] == '@')
                s += bfs(grid, r, c, 'S');

    return s;
}

struct Point {
    int r;
    int c;

    Point(int r, int c) : r{r}, c{c} {}

    auto operator<=>(const Point&) const = default;
};

struct PointHasher {
    auto operator()(const Point& p) const
    {
        // based on boost's hash_combine()
        size_t h = 0;
        h ^= p.r + 0x9e3779b9 + (h << 6) + (h >> 2);
        h ^= p.c + 0x9e3779b9 + (h << 6) + (h >> 2);
        return h;
    }
};

auto bfs(const Grid& grid, const vector<Point>& srcs)
{
    queue<pair<int, int>> q;
    for (const auto& p : srcs)
        q.emplace(p.r, p.c);

    vector<vector<int>> dist(ssize(grid), vector<int>(ssize(grid[0]), -1));
    for (const auto& p : srcs)
        dist[p.r][p.c] = 0;

    while (!q.empty()) {
        auto [r, c] = q.front();
        q.pop();

        auto nd = dist[r][c] + 1;

        for (auto [dr, dc] : Dirs) {
            auto nr = r + dr;
            auto nc = c + dc;

            if (grid[nr][nc] == '#')
                continue;

            if (dist[nr][nc] != -1)
                continue;

            q.emplace(nr, nc);
            dist[nr][nc] = nd;
        }
    }

    return dist;
}

struct State {
    vector<Point> points;

    int cost;
    int score;

    State(vector<Point> points, int cost, int score)
    : points{move(points)}
    , cost{cost}
    , score{score}
    {}

    bool operator==(const State& s) const
    {
        return points == s.points;
    }

    bool operator<(const State& s) const
    {
        if (score == s.score) {
            if (cost == s.cost)
                return points < s.points;
            else
                return cost < s.cost;
        } else {
            return score < s.score;
        }
    }
};

struct StateHasher {
    auto operator()(const State& s) const
    {
        // based on boost's hash_combine()
        size_t h = 0;
        for (const auto& p : s.points)
            h ^= PointHasher{}(p) + 0x9e3779b9 + (h << 6) + (h >> 2);
        return h;
    }
};

auto a_star(const Grid& grid, const vector<Point>& srcs, const vector<vector<int>>& dist2dsts)
{
    auto min_possible_cost2dsts = [&](const auto& points) {
        auto max_dist = 0;
        for (const auto& p : points)
            max_dist = max(max_dist, dist2dsts[p.r][p.c]);
        return max_dist;
    };

    set<State> sorted_set;
    unordered_set<State, StateHasher> open_set;
    unordered_set<State, StateHasher> closed_set;

    const State s{srcs, 0, min_possible_cost2dsts(srcs)};
    sorted_set.emplace(s);
    open_set.emplace(s);

    while (!open_set.empty()) {
        auto s = *sorted_set.begin();
        sorted_set.erase(sorted_set.begin());

        if (s.cost == s.score)
            return s.cost;

        open_set.erase(s);
        closed_set.emplace(s);

        auto next_cost = s.cost + 1;

        for (auto [dr, dc] : Dirs) {
            vector<Point> next_points;
            next_points.reserve(ssize(s.points));
            for (const auto& p : s.points) {
                auto nr = p.r + dr;
                auto nc = p.c + dc;
                if (grid[nr][nc] == '#')
                    next_points.push_back(p);
                else
                    next_points.emplace_back(nr, nc);
            }
            if (next_points == s.points)
                continue;

            auto next_score = next_cost + min_possible_cost2dsts(next_points);

            State next_s{move(next_points), next_cost, next_score};

            if (closed_set.find(next_s) == closed_set.end()) {
                if (auto it = open_set.find(next_s); it == open_set.end()) {
                    sorted_set.emplace(next_s);
                    open_set.emplace(move(next_s));
                } else if (next_s.score < it->score ||
                    (next_s.score == it->score && next_s.cost < it->cost)) {
                    sorted_set.erase(*it);
                    sorted_set.emplace(move(next_s));
                }
            }
        }
    }

    assert(false);
}

auto solve2(const Grid& grid)
{
    vector<Point> srcs;
    for (auto r = 0; r < ssize(grid); ++r)
        for (auto c = 0; c < ssize(grid[0]); ++c)
            if (grid[r][c] == '@')
                srcs.emplace_back(r, c);

    vector<Point> dsts;
    for (auto r = 0; r < ssize(grid); ++r)
        for (auto c = 0; c < ssize(grid[0]); ++c)
            if (grid[r][c] == 'S')
                dsts.emplace_back(r, c);

    auto dist2dsts = bfs(grid, dsts);

    return a_star(grid, srcs, dist2dsts);
}

int main()
{
    // assume that each room in grid has exactly one source and one destination

    Grid grid;
    auto p1 = 1l;
    auto p2 = 1l;

    string s;
    while (getline(cin, s)) {
        if (s.empty()) {
            p1 *= solve1(grid);
            p2 *= solve2(grid);
            grid.clear();
        } else {
            grid.push_back(move(s));
        }
    }

    if (!grid.empty()) {
        p1 *= solve1(grid);
        p2 *= solve2(grid);
    }

    cout << p1 << '\n';
    cout << p2 << '\n';

    return 0;
}

