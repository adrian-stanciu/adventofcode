#include <bits/stdc++.h>

#include "parser.hpp"

using namespace std;

auto solve1(const vector<string>& prog, long acc)
{
    for (const auto& instr : prog) {
        auto parts = split(instr, ' ');

        if (ssize(parts) > 5) {
            auto limit = str2num(parts.back());
            if (parts[7] == "<" && acc >= limit)
                continue;
            if (parts[7] == ">" && acc <= limit)
                continue;
        }

        if (parts[3] == "+")
            acc = acc + str2num(parts[4]);
        else if (parts[3] == "-")
            acc = str2num(parts[2]) - acc;
    }

    return acc;
}

struct Interval {
    long l;
    long r;

    auto operator<=>(const Interval&) const = default;

    [[nodiscard]] auto size() const
    {
        return r - l + 1;
    }
};

auto merge_adjacent_intervals(vector<Interval>& intervals)
{
    sort(begin(intervals), end(intervals));

    vector<Interval> merged_intervals{intervals[0]};

    for (auto i = 1; i < ssize(intervals); ++i) {
        const auto& curr = intervals[i];
        auto& prev = merged_intervals.back();

        if (curr.l == prev.r + 1)
            prev.r = curr.r;
        else
            merged_intervals.push_back(curr);
    }

    return merged_intervals;
}

auto solve2(vector<string> prog, long acc)
{
    reverse(begin(prog), end(prog));

    vector<Interval> curr_intervals;
    curr_intervals.emplace_back(acc, acc);

    for (const auto& instr : prog) {
        auto parts = split(instr, ' ');

        vector<Interval> next_intervals;
        next_intervals.reserve(ssize(curr_intervals));

        if (parts[3] == "+") {
            auto term = str2num(parts[4]);
            for (const auto& interval : curr_intervals)
                next_intervals.emplace_back(interval.l - term, interval.r - term);
        } else if (parts[3] == "-") {
            auto term = str2num(parts[2]);
            for (const auto& interval : curr_intervals)
                next_intervals.emplace_back(term - interval.r, term - interval.l);
        }

        if (ssize(parts) > 5) {
            auto comp = str2num(parts.back());

            vector<Interval> splitted_intervals;

            if (parts[7] == "<") {
                for (const auto& interval : next_intervals)
                    if (interval.l < comp)
                        splitted_intervals.emplace_back(interval.l, min(interval.r, comp - 1));

                for (const auto& interval : curr_intervals)
                    if (interval.r >= comp)
                        splitted_intervals.emplace_back(max(interval.l, comp), interval.r);
            } else if (parts[7] == ">") {
                for (const auto& interval : next_intervals)
                    if (interval.r > comp)
                        splitted_intervals.emplace_back(max(interval.l, comp + 1), interval.r);

                for (const auto& interval : curr_intervals)
                    if (interval.l <= comp)
                        splitted_intervals.emplace_back(interval.l, min(interval.r, comp));
            }

            curr_intervals = merge_adjacent_intervals(splitted_intervals);
        } else {
            curr_intervals.swap(next_intervals);
        }
    }

    return accumulate(begin(curr_intervals), end(curr_intervals), 0l,
        [](auto acc, const auto& interval) { return acc + interval.size(); });
}

int main()
{
    vector<string> prog;

    string instr;
    while (getline(cin, instr))
        prog.push_back(move(instr));

    cout << solve1(prog, 2026) << '\n';
    cout << solve2(prog, 2026) << '\n';

    return 0;
}

