#include <bits/stdc++.h>

#include "gauss_jordan.hpp"
#include "parser.hpp"

using namespace std;

auto solve(const vector<string>& v)
{
    unordered_map<string_view, int> ids;

    auto get_id = [&](auto name) {
        if (!ids.contains(name))
            ids.emplace(name, ssize(ids));
        return ids[name];
    };

    vector<vector<long>> mat;
    vector<vector<long>> rhs(2);

    auto add_row = [&](const auto& terms, auto x, auto y) {
        vector<long> row(ssize(ids), 0);

        for (const auto& [name, coef] : terms) {
            auto id = get_id(name);
            if (id >= ssize(row))
                row.resize(id + 1, 0);
            row[id] = coef;
        }

        mat.push_back(move(row));

        rhs[0].push_back(x);
        rhs[1].push_back(y);
    };

    for (const auto& s : v) {
        auto parts = split(string_view{s}, ' ');

        if (parts[2] == "at") {
            // A is at x,y => A = x,y
            vector<pair<string_view, int>> terms;
            terms.emplace_back(parts[0], 1);
            auto coords = split(parts[3], ',');
            add_row(terms, str2num(coords[0]), str2num(coords[1]));
        } else if (parts[2] == "between") {
            // A is between B and C => 2 * A - B - C = 0
            vector<pair<string_view, int>> terms;
            terms.emplace_back(parts[0], 2);
            terms.emplace_back(parts[3], -1);
            terms.emplace_back(parts[5], -1);
            add_row(terms, 0, 0);
        } else if (parts[3] == "from") {
            // A is dx,dy from B => A - B = dx,dy
            vector<pair<string_view, int>> terms;
            terms.emplace_back(parts[0], 1);
            terms.emplace_back(parts[4], -1);
            auto deltas = split(parts[2], ',');
            add_row(terms, str2num(deltas[0]), str2num(deltas[1]));
        }
    }

    for (auto& row : mat)
        row.resize(ssize(ids), 0);

    gauss_jordan_elimination(mat, rhs);

    auto find_sol = [&](auto target) {
        auto target_id = get_id(target);

        for (auto r = 0; r < ssize(mat); ++r)
            if (mat[r][target_id] != 0) {
                auto alone = true;

                for (auto c = 0; c < ssize(mat[0]); ++c)
                    if (c != target_id && mat[r][c] != 0) {
                        alone = false;
                        break;
                    }

                if (alone) {
                    vector<long> sol;
                    sol.reserve(ssize(rhs));;
                    for (const auto& vec : rhs)
                        sol.push_back(vec[r] / mat[r][target_id]);
                    return sol;
                }
            }

        assert(false);
    };

    auto sol1 = find_sol("SHOVEL");
    cout << sol1[0] << ',' << sol1[1] << '\n';

    auto sol2 = find_sol("X");
    cout << sol2[0] << ',' << sol2[1] << '\n';
}

int main()
{
    vector<string> v;

    string s;
    while (getline(cin, s))
        v.push_back(move(s));

    solve(v);

    return 0;
}

