#include <iostream>
#include <vector>
#include <map>
#include <deque>
using namespace std;

int main(void)
{
    int n, m;
    cin >> n >> m;
    vector<vector<int>> e(n + 1);
    for (int i = 0; i < m; ++i)
    {
        int u, v;
        cin >> u >> v;
        e[u].push_back(v);
        e[v].push_back(u);
    }

    int ans = 0;
    for (int u = 1; u <= n; ++u)
    {
        if (e[u].size() > 3)
        {
            ++ans;
            // cout << u << endl;
            continue;
        }

        int cnt = 0;
        for (int v : e[u])
        {
            if (e[v].size() > 3)
                ++cnt;
            else
            {
                int cnt2 = 0;
                for (int i : e[u])
                    for (int j : e[v])
                        if (i == j)
                            ++cnt2;
                int cnt1 = e[u].size() + e[v].size() - 2 - cnt2;
                int score = e[u].size() + e[v].size() - 2;
                if (cnt2 > 1)
                    score -= 4;
                else if (cnt2 == 1)
                    score -= 2 + min(cnt1, 1);
                else
                    score -= min(cnt1, 2);
                if (score >= 1)
                    ++cnt;
            }
        }
        if (cnt >= 2)
        {
            ++ans;
            // cout << u << endl;
        }
    }
    deque<int> q;
    q.clear();
    cout << ans;
}