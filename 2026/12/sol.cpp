#include <bits/stdc++.h>

using namespace std;

struct RoomSpec {
    vector<string> rec;
    vector<string> mun;
};

struct Door {
    long r;
    long c;

    auto operator<=>(const Door&) const = default;
};

struct Room {
    long sz;
    vector<Door> doors;
    vector<vector<long>> dist;
};

static constexpr array<pair<int, int>, 4> Dirs{
    {{-1, 0}, {0, -1}, {1, 0}, {0, 1}}
};

static constexpr auto Inf{numeric_limits<long>::max()};

auto bfs(const vector<string>& grid, long src_r, long src_c)
{
    auto sz = ssize(grid);

    queue<pair<long, long>> q;
    q.emplace(src_r, src_c);

    vector<vector<long>> dist(sz, vector<long>(sz, Inf));
    dist[src_r][src_c] = 0;

    while (!q.empty()) {
        auto [r, c] = q.front();
        q.pop();

        auto d = dist[r][c];

        for (auto [dr, dc] : Dirs) {
            auto nr = r + dr;
            if (nr < 0 || nr == sz)
                continue;
            auto nc = c + dc;
            if (nc < 0 || nc == sz)
                continue;

            if (grid[nr][nc] == '#')
                continue;

            if (dist[nr][nc] != Inf)
                continue;

            q.emplace(nr, nc);
            dist[nr][nc] = d + 1;
        }
    }

    return dist;
}

auto keep_open_doors(const Room& room)
{
    Room minimal_room;
    minimal_room.sz = room.sz;

    vector<int> open_doors;

    auto num_doors = ssize(room.doors);
    for (auto i = 0; i < num_doors; ++i)
        if (count(begin(room.dist[i]), end(room.dist[i]), Inf) < num_doors - 1)
            open_doors.push_back(i);

    for (auto i : open_doors) {
        minimal_room.doors.push_back(room.doors[i]);
        minimal_room.dist.emplace_back();
        for (auto j : open_doors)
            minimal_room.dist.back().push_back(room.dist[i][j]);
    }

    return minimal_room;
}

auto build_mun_room(const vector<string>& mun)
{
    auto sz = ssize(mun);

    Room room;
    room.sz = sz;

    // assume that doors are not in corners
    assert(mun[0][0] == '#' && mun[0][sz - 1] == '#' &&
        mun[sz - 1][0] == '#' && mun[sz - 1][sz - 1] == '#');

    for (auto i = 1; i < sz - 1; ++i) {
        if (mun[0][i] == '.')
            room.doors.emplace_back(0, i);
        if (mun[sz - 1][i] == '.')
            room.doors.emplace_back(sz - 1, i);
        if (mun[i][0] == '.')
            room.doors.emplace_back(i, 0);
        if (mun[i][sz - 1] == '.')
            room.doors.emplace_back(i, sz - 1);
    }

    auto num_doors = ssize(room.doors);
    room.dist = vector(num_doors, vector<long>(num_doors));

    for (auto i = 0; i < num_doors; ++i) {
        auto dist = bfs(mun, room.doors[i].r, room.doors[i].c);
        for (auto j = 0; j < num_doors; ++j)
            room.dist[i][j] = dist[room.doors[j].r][room.doors[j].c];
    }

    return keep_open_doors(room);
}

auto build_rec_room(const vector<string>& rec, const unordered_map<char, Room>& c_rooms)
{
    auto sz = ssize(rec);
    auto c_sz = c_rooms.at(rec[0][0]).sz;

    Room room;
    room.sz = sz * c_sz;

    auto add_doors = [&](auto r, auto c) {
        const auto& c_room = c_rooms.at(rec[r][c]);

        for (const auto& c_door : c_room.doors) {
            const Door door{r * c_sz + c_door.r, c * c_sz + c_door.c};
            if (door.r == 0 || door.r == room.sz - 1 ||
                door.c == 0 || door.c == room.sz - 1)
                room.doors.push_back(door);
        }
    };

    for (auto r = 0; r < sz; ++r) {
        add_doors(r, 0);
        add_doors(r, sz - 1);
    }
    for (auto c = 1; c < sz - 1; ++c) {
        add_doors(0, c);
        add_doors(sz - 1, c);
    }

    auto c_door_index = [&](const auto& u) -> int {
        const auto& c_room = c_rooms.at(rec[u.r / c_sz][u.c / c_sz]);
        const Door c_door{u.r % c_sz, u.c % c_sz};

        if (auto it = find(begin(c_room.doors), end(c_room.doors), c_door);
            it != end(c_room.doors))
            return distance(begin(c_room.doors), it);
        else
            return -1;
    };

    auto next = [&](const auto& u) {
        vector<pair<Door, long>> next;

        auto r = u.r / c_sz;
        auto c = u.c / c_sz;
        const auto& c_room = c_rooms.at(rec[r][c]);

        // reachable doors in the same room
        auto num_c_doors = ssize(c_room.doors);
        for (auto i = c_door_index(u), j = 0; j < num_c_doors; ++j)
            if (j != i && c_room.dist[i][j] != Inf) {
                const Door v{r * c_sz + c_room.doors[j].r, c * c_sz + c_room.doors[j].c};
                next.emplace_back(v, c_room.dist[i][j]);
            }

        // reachable door in an adjacent room
        for (auto [dr, dc] : Dirs) {
            const Door v{u.r + dr, u.c + dc};
            if (v.r < 0 || v.r == room.sz)
                continue;
            if (v.c < 0 || v.c == room.sz)
                continue;

            if (v.r / c_sz == r && v.c / c_sz == c)
                continue;

            if (c_door_index(v) != -1)
                next.emplace_back(v, 1);
        }

        return next;
    };

    auto dijkstra = [&](const auto& src) {
        priority_queue<pair<long, Door>, vector<pair<long, Door>>, greater<>> pq;
        pq.emplace(0, src);

        map<Door, long> dist;
        dist.emplace(src, 0);

        while (!pq.empty()) {
            auto [d_u, u] = pq.top();
            pq.pop();

            if (d_u > dist[u])
                continue;

            for (const auto& [v, d_uv] : next(u)) {
                auto d_v = d_u + d_uv;
                if (auto it = dist.find(v); it == end(dist) || it->second > d_v) {
                    pq.emplace(d_v, v);
                    if (it != end(dist))
                        it->second = d_v;
                    else
                        dist.emplace(v, d_v);
                }
            }
        }

        return dist;
    };

    auto num_doors = ssize(room.doors);
    room.dist = vector(num_doors, vector<long>(num_doors));

    for (auto i = 0; i < num_doors; ++i) {
        auto dist = dijkstra(room.doors[i]);
        for (auto j = 0; j < num_doors; ++j)
            if (auto it = dist.find(room.doors[j]); it != end(dist))
                room.dist[i][j] = it->second;
            else
                room.dist[i][j] = Inf;
    }

    return keep_open_doors(room);
}

auto solve(const unordered_map<char, RoomSpec>& room_specs, char top_id, int num_expansions)
{
    unordered_map<char, Room> rooms;

    for (const auto& [id, room_spec] : room_specs)
        rooms.emplace(id, build_mun_room(room_spec.mun));

    auto iters = num_expansions + 1;
    while (iters--) {
        unordered_map<char, Room> next_rooms;

        for (const auto& [id, room_spec] : room_specs)
            next_rooms.emplace(id, build_rec_room(room_spec.rec, rooms));

        rooms.swap(next_rooms);
    }

    const auto& top_room = rooms.at(top_id);

    auto min_dist = Inf;

    auto num_top_room_doors = ssize(top_room.doors);
    for (auto i = 0; i < num_top_room_doors; ++i) {
        if (top_room.doors[i].c != 0)
            continue;

        for (auto j = 0; j < num_top_room_doors; ++j) {
            if (top_room.doors[j].c != top_room.sz - 1)
                continue;

            min_dist = min(min_dist, top_room.dist[i][j]);
        }
    }

    return min_dist;
}

int main()
{
    unordered_map<char, RoomSpec> room_specs;

    auto read_room_mode = [](auto& room_mode) {
        string row;
        while (getline(cin, row)) {
            if (row.empty())
                return;
            room_mode.push_back(move(row));
        }
    };

    string s;
    while (getline(cin, s)) {
        auto id = s[6];

        cin.ignore(); // empty line

        RoomSpec room_spec;
        read_room_mode(room_spec.rec);
        read_room_mode(room_spec.mun);

        cin.ignore(); // empty line

        room_specs.emplace(id, move(room_spec));
    }

    cout << solve(room_specs, 'T', 8) << '\n';

    return 0;
}

