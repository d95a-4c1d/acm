#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main(void)
{
    int L, n, m, P, G;
    cin >> L >> n >> m >> P >> G;
    vector<vector<int>> track(L + 1);
    for (int i = 1; i <= n; ++i)
    {
        int t, l;
        cin >> t >> l;
        track[l].push_back(t);
    }
    for (int i = 1; i <= L; ++i)
        sort(track[i].begin(), track[i].end(), greater<>());
    long long score = 0;
    int combo = 0, C = 0;
    int p = 0, g = 0, miss = 0;
    for (int i = 1; i <= m; ++i)
    {
        string op;
        cin >> op;
        if (op == "B")
        {
            int s, l;
            cin >> s >> l;
            for (int l = 1; l <= L; ++l)
            {
                while (!track[l].empty() && s - track[l].back() >= G)
                {
                    ++miss;
                    combo = 0;
                    track[l].pop_back();
                }
            }
            if (track[l].empty() || track[l].back() - s > G)
                continue; // 空敲
            if (abs(track[l].back() - s) <= P)
                ++p, score += 300;
            else
                ++g, score += 100;
            C = max(C, ++combo);
            track[l].pop_back();
        }
        else
        {
            int s;
            cin >> s;
            for (int l = 1; l <= L; ++l)
            {
                while (!track[l].empty() && s - track[l].back() >= G)
                {
                    ++miss;
                    combo = 0;
                    track[l].pop_back();
                }
            }
            cout << score << ' ' << combo << '\n';
        }
    }
    for (int l = 1; l <= L; ++l)
    {
        while (!track[l].empty())
        {
            ++miss;
            combo = 0;
            track[l].pop_back();
        }
    }
    cout << p << ' ' << g << ' ' << miss << '\n';
    cout << score << '\n';
    cout << C << '\n';
}