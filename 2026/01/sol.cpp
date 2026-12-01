#include <bits/stdc++.h>

using namespace std;

int main()
{
    auto prod = [](const auto& from, const auto& to) {
        return accumulate(from, to, 1l, [](auto acc, auto freq2id) {
            return acc * freq2id.second;
        });
    };

    unordered_map<int, int> id2freq;

    int id;
    while (cin >> id)
        ++id2freq[id];

    auto num_ids = id2freq.size();
    assert(num_ids >= 3);

    vector<pair<int, int>> sorted_freq2id;
    sorted_freq2id.reserve(num_ids);
    for (const auto& [id, freq] : id2freq)
        sorted_freq2id.emplace_back(freq, id);

    sort(begin(sorted_freq2id), end(sorted_freq2id));

    cout << prod(rbegin(sorted_freq2id), rbegin(sorted_freq2id) + 3) << '\n';
    cout << prod(begin(sorted_freq2id), begin(sorted_freq2id) + 3) << '\n';

    return 0;
}

