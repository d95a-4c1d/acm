#include <cstdio>
#include <vector>
#include <queue>
#include <utility>
#include <algorithm>
#include <functional>
#define int long long
const int INF = 0x3f3f3f3f;
using namespace std;

signed main(void)
{
    int n, m, s, t;
    scanf("%lld%lld%lld%lld", &n, &m, &s, &t);

    vector<int> hd(n + 1, -1), nxt(2 * m), to(2 * m), flw(2 * m);
    int cnt = -1;
    auto add = [&](int u, int v, int w)
    {
        nxt[++cnt] = hd[u];
        to[cnt] = v, flw[cnt] = w;
        hd[u] = cnt;
    };
    while (m--)
    {
        int u, v, w;
        scanf("%lld%lld%lld", &u, &v, &w);
        add(u, v, w), add(v, u, 0);
        // printf("%lld -> %lld: %lld, %lld\n", u, v, cnt - 1, cnt);
    }

    int ans = 0;
    vector<int> pre(n + 1, -2), minn(n + 1, INF);
    auto bfs = [&](int s, int t)
    {
        queue<int> q;
        vector<bool> vis(n + 1);
        q.push(s), vis[s] = true;
        while (!q.empty())
        {
            int u = q.front();
            q.pop();
            if (u == t) return true;
            else for (int i = hd[u]; ~i; i = nxt[i])
            {
                int v = to[i], w = flw[i];
                if (!w || vis[v]) continue;
                vis[v] = true;
                pre[v] = i, minn[v] = min(minn[u], w);
                q.push(v);
            }
        }
        return false;
    };

    // int count = 0;
    auto flow = [&](void)
    {
        // printf("#%lld:\n", ++count);
        for (int e = pre[t]; e != -2; e = pre[to[e^1]])
        {
            flw[e] -= minn[t];
            flw[e^1] += minn[t];
            // printf("%lld -> %lld\n", to[e^1], to[e]);
        }
        ans += minn[t];
        // printf("flowed %lld\n", minn[t]);
    };

    while (bfs(s, t)) flow();

    printf("%lld\n", ans);
    return 0;
}