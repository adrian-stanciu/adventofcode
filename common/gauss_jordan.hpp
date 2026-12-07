#pragma once

#include <algorithm>
#include <cassert>
#include <numeric>
#include <vector>

namespace {
    template <typename T>
    auto gauss_jordan_elimination(std::vector<std::vector<T>>& mat,
        std::vector<std::vector<T>>& rhs)
    {
        auto n = std::ssize(mat);
        auto m = std::ssize(mat[0]);

        auto reduce = [&](auto r) {
            auto _gcd = std::abs(rhs[0][r]);
            for (const auto& vec : rhs)
                _gcd = std::gcd(_gcd, vec[r]);

            for (auto c = 0; c < m; ++c)
                _gcd = std::gcd(_gcd, std::abs(mat[r][c]));

            if (_gcd > 1) {
                for (auto c = 0; c < m; ++c)
                    mat[r][c] /= _gcd;
                for (auto& vec : rhs)
                    vec[r] /= _gcd;
            }

            for (auto c = 0; c < m; ++c)
                if (mat[r][c] != 0) {
                    if (mat[r][c] < 0) {
                        for (auto j = 0; j < m; ++j)
                            mat[r][j] *= -1;
                        for (auto& vec : rhs)
                            vec[r] *= -1;
                    }
                    break;
                }
        };

        auto eliminate = [&](auto pivot, auto r, auto c) {
            auto multi_pivot = mat[pivot][c];
            auto multi_r = mat[r][c];

            for (auto col = 0; col < m; ++col)
                mat[r][col] = multi_pivot * mat[r][col] - multi_r * mat[pivot][col];
            for (auto& vec : rhs)
                vec[r] = multi_pivot * vec[r] - multi_r * vec[pivot];

            reduce(r);
        };

        std::vector<T> pivots(m, -1);

        for (auto pivot = 0, c = 0; c < m; ++c) {
            for (auto r = pivot; r < n; ++r)
                if (mat[r][c] != 0) {
                    std::swap(mat[pivot], mat[r]);
                    for (auto& vec : rhs)
                        std::swap(vec[pivot], vec[r]);
                    pivots[c] = pivot;
                    break;
                }

            if (pivots[c] == -1)
                continue;

            reduce(pivot);

            for (auto r = pivot + 1; r < n; ++r)
                if (mat[r][c] != 0)
                    eliminate(pivot, r, c);

            ++pivot;
        }

        for (auto c = m - 1; c >= 0; --c)
            if (pivots[c] != -1)
                for (auto r = pivots[c] - 1; r >= 0; --r)
                    if (mat[r][c] != 0)
                        eliminate(pivots[c], r, c);

        std::vector<T> pivots_coefs(n, 1);
        for (auto c = 0; c < m; ++c)
            if (auto pivot = pivots[c]; pivot != -1)
                pivots_coefs[pivot] = mat[pivot][c];

        for (auto r = m - std::count(std::begin(pivots), std::end(pivots), -1); r < n; ++r)
            for (const auto& vec : rhs)
                assert(vec[r] == 0);

        return std::make_pair(pivots, pivots_coefs);
    }
}

