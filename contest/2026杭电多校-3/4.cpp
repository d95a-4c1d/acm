#include <iostream>
#include <vector>
#include <cstring>
#include <queue>
#define int long long
using namespace std;

const int N = 1.2e4 + 5;
const int M = 1.2e7 + 5;
const int INF = 0x3f3f3f3f;

struct Solution
{
    struct qxx
    {
        int nex, t, v, c;
    };

    qxx e[M];
    int h[N], cnt = 1;

    void add_path(int f, int t, int v, int c)
    {
        e[++cnt] = qxx{h[f], t, v, c}, h[f] = cnt;
    }

    void add_flow(int f, int t, int v, int c)
    {
        add_path(f, t, v, c);
        add_path(t, f, 0, -c);
    }

    int dis[N], pre[N], incf[N];
    bool vis[N];

    int n, m, s, t;

    bool spfa()
    {
        memset(dis, 0x3f, sizeof(dis));
        queue<int> q;
        q.push(s), dis[s] = 0, incf[s] = INF, incf[t] = 0;
        while (q.size())
        {
            int u = q.front();
            q.pop();
            vis[u] = false;
            for (int i = h[u]; i; i = e[i].nex)
            {
                const int &v = e[i].t, &w = e[i].v, &c = e[i].c;
                if (!w || dis[v] <= dis[u] + c)
                    continue;
                dis[v] = dis[u] + c, incf[v] = min(w, incf[u]), pre[v] = i;
                if (!vis[v])
                    q.push(v), vis[v] = true;
            }
        }
        return incf[t];
    }

    int maxflow, mincost;

    void update()
    {
        maxflow += incf[t];
        for (int u = t; u != s; u = e[pre[u] ^ 1].t)
        {
            e[pre[u]].v -= incf[t], e[pre[u] ^ 1].v += incf[t];
            mincost += incf[t] * e[pre[u]].c;
        }
    }

    // 调用：while(spfa())update();

    void solve(void)
    {
        cin >> n >> m;
        for (int i = 1; i <= n; ++i)
        {
            int x;
            cin >> x;
            add_flow(1, 1 + i, 1, 0);
            for (int j = 1; j <= x; ++j)
            {
                int id;
                cin >> id;
                add_flow(1 + i, 1 + n + id, 1, 0);
            }
        }
        for (int i = 1; i <= m; ++i)
        {
            int y;
            cin >> y;
            for (int j = 1; j <= y; ++j)
            {
                int w;
                cin >> w;
                add_flow(1 + n + i, 1 + n + m + 1, 1, w);
            }
        }
        s = 1, t = 1 + n + m + 1;
        while(spfa())update();
        cout << mincost << '\n';
    }
};

signed main(void)
{
    int T;
    cin >> T;
    while (T--)
    {
        Solution *s = new Solution();
        s->solve();
        delete s;
    }
}