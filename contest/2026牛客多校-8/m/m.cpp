#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <array>
using namespace std;

using ll = long long;

void fio(void)
{
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
}

int main(void)
{
    fio();

    int n;
    ll m;
    cin >> n >> m;

    // Trie: node 0 is the root, ch[u][c] = child (0 if absent).
    // prev[u] = latest usage of node u (0 = never used yet).
    vector<array<int, 26>> ch(1);
    vector<int> prev(1, 0);

    // Paid intervals [prev[u], i-1] grouped by left endpoint L.
    vector<vector<int>> byL(n + 2);

    // delta[i] = net need-drift at position i: static part (nodes first used
    // at i minus nodes last used at i) plus deferred expiries of chosen
    // intervals (a chosen [L,R] registers +1 at R+1, where it stops covering).
    vector<int> delta(n + 2, 0);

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
            {
                ++delta[i];
            }
            else
            {
                // consecutive usages (prev[u], i): interval [prev[u], i-1]
                byL[prev[u]].push_back(i - 1);
            }
            prev[u] = i;
        }
    }

    // ans = N_n (total edges of the final trie) + chosen paid intervals.
    ll ans = ch.size() - 1;

    // Last usage of each node: free deletion after it reduces size for free.
    for (size_t u = 1; u < ch.size(); ++u)
        --delta[prev[u]];

    // Greedy interval covering. need = N_i - m - free(i) - cur(i): the number
    // of extra chosen intervals still required at position i, maintained
    // incrementally across positions via the drift events in ev.
    priority_queue<int> pq;
    ll need = -m; // need_0 = N_0 - m - free(0) - cur_0 = -m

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
                continue; // expired: covers nothing from now on
            ++ans;
            --need;
            ++delta[R + 1]; // deferred expiry: stops covering at R+1
        }
    }

    cout << ans << '\n';
    return 0;
}
