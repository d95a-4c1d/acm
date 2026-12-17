#include <iostream>
#include <vector>
#include <utility>
#include <queue>
#include <climits>
#include <cassert>
#include <algorithm>

template <typename T>
using V = std::vector<T>;

template <typename T1, typename T2>
using P = std::pair<T1, T2>;

using ll = long long;
using Graph = V<V<P<int, int>>>;

const ll LLINF = 0x3f3f3f3f3f3f3f3fLL;
const int INF = 0x3f3f3f3f;

struct DinicGraph
{
    Graph e;
    size_t tot;
    V<ll> cap, w;
    DinicGraph(int n) : e(n + 1), tot(1), cap(2, 0), w(2, 0) {}
    void link(int u, int v, ll cap_, ll w_)
    {
        int id = ++tot, rid = ++tot;
        assert((id ^ 1) == rid);
        e[u].push_back({v, id});
        e[v].push_back({u, rid});
        cap.push_back(cap_);
        cap.push_back(0);
        w.push_back(w_);
        w.push_back(-w_);
        assert(cap[id] == cap_);
        assert(cap[rid] == 0);
        assert(w[id] == w_);
        assert(w[rid] == -w_);
        assert(cap.size() == tot + 1);
        assert(w.size() == tot + 1);
    }
};

void SPFA(const Graph &e, const V<ll> &cap, const V<ll> &w, int s, V<ll> &dis)
{
    dis.assign(e.size(), LLINF);
    V<bool> inq(e.size());
    std::queue<int> q;
    q.push(s), dis[s] = 0, inq[s] = true;
    while (!q.empty())
    {
        int u = q.front();
        q.pop(), inq[u] = false;
        for (auto [v, id] : e[u])
        {
            if (!cap[id] || dis[u] + w[id] >= dis[v])
                continue;
            dis[v] = dis[u] + w[id];
            if (!inq[v])
                q.push(v), inq[v] = true;
        }
    }
}

void getflow(const Graph &e, V<ll> &cap, const V<ll> &w, const V<ll> &dis, int s, int t, ll &g_flow, ll &g_cost)
{
    ll cost = 0;
    V<bool> vis(e.size());
    V<int> cur(e.size());
    auto dfs = [&](auto &&self, int u, const ll lim) -> ll
    {
        if (u == t)
            return lim;
        vis[u] = true;
        ll flow = 0;
        for (int &i = cur[u]; i < (int)e[u].size(); ++i)
        {
            auto [v, id] = e[u][i];
            if (vis[v] || cap[id] == 0 || dis[v] != dis[u] + w[id])
                continue;
            ll ret = self(self, v, std::min(lim - flow, cap[id]));
            cap[id ^ 1] += ret, cap[id] -= ret, cost += ret * w[id];
            if ((flow += ret) == lim)
                break;
        }
        vis[u] = false;
        return flow;
    };
    ll flow = dfs(dfs, s, INF);
    g_flow += flow, g_cost += cost;
}

P<ll, ll> dinic(const Graph &e, V<ll> cap, const V<ll> &w, int s, int t)
{
    V<ll> dis;
    ll flow = 0, cost = 0;
    while (SPFA(e, cap, w, s, dis), dis[t] != LLINF)
        getflow(e, cap, w, dis, s, t, flow, cost);
    return {flow, cost};
}

void solve(void)
{
    using std::cin, std::cout;
    int n, m, k;
    cin >> n >> m >> k;
    auto uid = [=](int i) {return i + 1;};
    auto vid = [=](int i) {return n + i + 1;};
    int s = 1, t = 1 + n + m + 1;
    DinicGraph g(n + m + 2);
    for (int i = 1; i <= n; ++i)
        g.link(s, uid(i), 1, 0);
    for (int i = 1; i <= k; ++i)
    {
        int u, v, w;
        cin >> u >> v >> w;
        g.link(uid(u), vid(v), 1, -w);
    }
    for (int i = 1; i <= m; ++i)
        g.link(vid(i), t, 1, 0);
    auto [flow, cost] = dinic(g.e, move(g.cap), g.w, s, t);
    cout << flow << ' ' << -cost << '\n';
}

int main(void)
{
    std::cin.tie(nullptr)->sync_with_stdio(false);
    solve();
}