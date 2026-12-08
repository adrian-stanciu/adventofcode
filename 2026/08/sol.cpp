#include <bits/stdc++.h>

#include "parser.hpp"

using namespace std;

auto solve(const string& seed, long pass_off, long pass_len)
{
    const auto seed_len = ssize(seed);

    auto sum_1_n = [](auto n) {
        return n * (n + 1) / 2;
    };

    auto compute_char_at = [&](auto off) {
        while (off > seed_len) {
            const auto char_num = off - seed_len;

            auto block_num = static_cast<long>(sqrt(2 * char_num));
            if (sum_1_n(block_num) < char_num)
                ++block_num;

            const auto off_in_block = char_num - sum_1_n(block_num - 1);
            const auto off_in_reversed_block = block_num - off_in_block;

            off = block_num + off_in_reversed_block;
        }

        return seed[off - 1];
    };

    string pass;

    for (auto i = 0l; i < pass_len; ++i)
        pass.push_back(compute_char_at(pass_off + i));

    return pass;
}

int main()
{
    auto seed = []() {
        string s;
        getline(cin, s);
        return string{split(string_view{s}, ' ').back()};
    }();

    auto read_num = []() {
        string s;
        getline(cin, s);
        return str2num(split(string_view{s}, ' ').back());
    };

    auto pass_off = read_num();
    auto pass_len = read_num();

    cout << solve(seed, pass_off, pass_len) << '\n';
    cout << solve(seed, pass_off + 100'000'000'000'000l, pass_len) << '\n';

    return 0;
}

