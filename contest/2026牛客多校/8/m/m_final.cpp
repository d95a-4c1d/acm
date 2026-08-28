#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <array>
using namespace std;

using ll = long long;

int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);

    int n;
    ll m;
    cin >> n >> m;

    vector<array<int, 26>> ch(1);
    vector<int> prev(1, 0), delta(n + 2, 0);
    vector<vector<int>> byL(n + 2);

    for (int i = 1; i <= n; ++i)
    {
        string s;
        cin >> s;
        int u = 0;
        for (char c : s)
        {
            int d = c - 'a';
            if (ch[u][d] == 0)
            {
                ch[u][d] = ch.size();
                ch.emplace_back();
                prev.push_back(0);
            }
            u = ch[u][d];
            if (prev[u] == 0)
                ++delta[i];
            else
                byL[prev[u]].push_back(i - 1);
            prev[u] = i;
        }
    }

    ll ans = ch.size() - 1;
    for (size_t u = 1; u < ch.size(); ++u)
        --delta[prev[u]];

    priority_queue<int> pq;
    ll need = -m;
    for (int i = 1; i <= n; ++i)
    {
        for (int R : byL[i])
            pq.push(R);

        need += delta[i];

        while (need > 0)
        {
            if (pq.empty())
                break;

            int R = pq.top();
            pq.pop();

            if (R < i)
                continue;
            
            ++ans, --need;
            ++delta[R + 1];
        }
    }

    cout << ans << '\n';
    return 0;
}
