#include <iostream>
#include <vector>
#include <set>
#include <algorithm>
using namespace std;

struct Ev
{
    enum Type
    {
        Bit,
        TimeOut,
        Query
    } type;
    int time, l, id;

    friend bool operator<(const Ev &lhs, const Ev &rhs)
    {
        if (lhs.time != rhs.time)
            return lhs.time < rhs.time;
        return (int)lhs.type < (int)rhs.type;
    }
};

signed main(void)
{
    int L, n, m, P, G;
    cin >> L >> n >> m >> P >> G;

    vector<bool> bitten(n + 1);
    // pair<TimeOut, Time>
    vector<set<pair<int, int>>> tracks(L + 1);
    vector<Ev> evs;

    for (int i = 1; i <= n; ++i)
    {
        int t, l;
        cin >> t >> l;
        tracks[l].insert({t + G, i});
        evs.push_back({Ev::TimeOut, t + G, l, i});
    }

    for (int i = 1; i <= m; ++i)
    {
        string op;
        cin >> op;
        if (op == "B")
        {
            int s, l;
            cin >> s >> l;
            evs.push_back({Ev::Bit, s, l, 0});
        }
        else
        {
            int s;
            cin >> s;
            evs.push_back({Ev::Query, s, 0, 0});
        }
    }

    sort(evs.begin(), evs.end());

    long long score = 0;
    int combo = 0, C = 0;
    int p = 0, g = 0, miss = 0;
    for (auto [type, time, l, id] : evs)
    {
        switch (type)
        {
        case Ev::Bit:
        {
            auto it = tracks[l].lower_bound(make_pair(time, 0));
            if (it == tracks[l].end())
                continue;
            int mid = it->first - G;
            if (time < mid - G)
                continue;
            if (abs(time - mid) <= P)
                ++p, score += 300;
            else
                ++g, score += 100;
            C = max(C, ++combo);
            bitten[it->second] = true;
            tracks[l].erase(it);
            break;
        }

        case Ev::TimeOut:
        {
            if (!bitten[id])
                combo = 0, ++miss;
            break;
        }

        case Ev::Query:
        {
            cout << score << ' ' << combo << '\n';
            break;
        }
        default:
            break;
        }
    }
    cout << p << ' ' << g << ' ' << miss << '\n';
    cout << score << '\n';
    cout << C << '\n';
}