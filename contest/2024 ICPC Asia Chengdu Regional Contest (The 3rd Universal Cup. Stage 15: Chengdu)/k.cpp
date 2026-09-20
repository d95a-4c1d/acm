#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>
#include <unordered_map>
#include <cassert>
using namespace std;
template <typename T>
using V = vector<T>;
template <typename T1, typename T2>
using P = pair<T1, T2>;
template <typename K, typename V>
using ll = long long;
#define sz(x) (int)x.size()
#define all(x) x.begin(), x.end()
#define ls(x) (((x) << 1) | 0)
#define rs(x) (((x) << 1) | 1)
const int INF = 0x3f3f3f3f;

template <typename K, typename V>
struct M
{
    V unit;
    unordered_map<K, V> mp;
    V &operator[](const K &idx)
    {
        return mp.try_emplace(idx, unit).first->second;
    }
    void set_all(V x)
    {
        mp.clear();
        unit = x;
    }
};

struct PrimalDual
{
    struct E
    {
        int v, c, w;
    };

    vector<tuple<int, int, int, int>> rec;
    void add(int u, int v, int c, int w)
    {
        rec.emplace_back(u, v, c, w);
    }

    M<int, V<int>> e;
    V<E> es;
    void build(void)
    {
        sort(rec.begin(), rec.end());
        rec.erase(unique(all(rec)), rec.end());
        es.resize(sz(rec) * 2);
        // for (auto [u, v, c, w] : rec)
        //     printf("%d %d %d %d\n", u, v, c, w);
        for (int i = 0; i < sz(rec); ++i)
        {
            auto [u, v, c, w] = rec[i];
            es[ls(i)] = {v, c, w}, e[u].push_back(ls(i));
            es[rs(i)] = {u, 0, -w}, e[v].push_back(rs(i));
        }
        rec.clear();
    }

    int s, t;
    M<int, int> dis, h;
    P<int, int> run(int s_, int t_)
    {
        s = s_, t = t_;
        int ans1 = 0, ans2 = 0;
        spfa();
        h.mp = dis.mp;
        while (dijkstra())
        {
            auto [res1, res2] = dfs();
            ans1 += res1, ans2 += res2;
            for (auto &[k, v] : dis.mp)
                h[k] += v;
        }
        return {ans1, ans2};
    }

    bool dijkstra(void)
    {
        vis.set_all(false);
        dis.set_all(INF);
        priority_queue<P<int, int>, V<P<int, int>>, greater<>> q;
        q.push({0, s});
        dis[s] = 0;
        while (!q.empty())
        {
            auto [d, u] = q.top();
            q.pop();
            if (vis[u])
                continue;
            vis[u] = true;
            for (int id : e[u])
            {
                auto [v, c, w] = es[id];
                int w_ = h[u] + w - h[v];
                if (!vis[v] && c && dis[u] + w_ < dis[v])
                    dis[v] = dis[u] + w_, q.push({dis[v], v});
            }
        }
        return dis[t] != INF;
    }

    M<int, bool> inq;
    bool spfa(void)
    {
        queue<int> q;
        dis.set_all(INF);
        inq.set_all(false);
        q.push(s), dis[s] = 0, inq[s] = true;
        while (!q.empty())
        {
            int u = q.front();
            // cout << u << '\n';
            q.pop();
            inq[u] = false;
            for (int id : e[u])
            {
                auto [v, c, w] = es[id];
                if (c && dis[u] + w < dis[v])
                {
                    dis[v] = dis[u] + w;
                    if (!inq[v])
                        q.push(v), inq[v] = true;
                }
            }
        }
        return dis[t] != INF;
    }

    M<int, int> cur;
    M<int, bool> vis;
    P<int, int> dfs(void)
    {
        cur.set_all(0);
        vis.set_all(false);
        return dfs(s, INF);
    }
    P<int, int> dfs(int u, int budget)
    {
        int rf = 0, rw = 0;
        if (u == t || !budget)
            return {budget, 0};
        vis[u] = true;

        for (int &i = cur[u]; i < sz(e[u]); ++i)
        {
            int id = e[u][i];
            auto &[v, c, w] = es[id];
            int w_ = h[u] + w - h[v];
            if (c && !vis[v] && dis[u] + w_ == dis[v])
            {
                auto [df, dw] = dfs(v, min(budget, c));
                rf += df, c -= df, rw += dw + w * df;
                es[id ^ 1].c += df;
                if ((budget -= df) <= 0)
                    break;
            }
        }
        vis[u] = false;
        return {rf, rw};
    }
};

V<int> pri;
V<bool> vis;
void euler(void)
{
    const int N = 1e5 + 5;
    pri.clear();
    vis.assign(N, false);
    for (int i = 2; i < N; ++i)
    {
        if (!vis[i])
            pri.push_back(i);
        for (int p : pri)
        {
            if (p * i >= N)
                break;
            vis[p * i] = true;
            if (i % p == 0)
                break;
        }
    }
}

void smoke(void)
{
    euler();
    const int target[] = {2, 3, 5, 7, 11, 13};
    for (int i = 0; i < 6; ++i)
        assert(pri[i] == target[i]);
}

int get_f(const int x)
{
    int cnt = 0, tmp = x;
    for (int p : pri)
    {
        if (p * p > x)
            break;
        while (tmp % p == 0)
            tmp /= p, ++cnt;
    }
    if (tmp != 1)
        ++cnt;
    // printf("f(%d): %d\n", x, cnt);
    return cnt;
}

struct Solution
{
    const int s = -1, t = -2;
    // Dinic dinic;
    PrimalDual pd;

    int n;
    V<int> a;

    M<int, bool> vis;
    void gen_graph(void)
    {
        for (int i = 1; i <= n; ++i)
        {
            vis.set_all(false);
            pd.add(s, a[i], 1, 0);
            int fai = get_f(a[i]);
            dfs(a[i], a[i], fai, fai);
        }
    }

    void dfs(int u, int x, int fu, int fx)
    {
        if (vis[u])
            return;
        vis[u] = true;
        int maxp = u;
        pd.add(x, u, INF, fu - fx);
        pd.add(u, t, 1, 0);
        if (u == 1)
            return;
        // printf("f(%d): %d, f(%d): %d\n", u, fu, x, fx);
        for (int p : pri)
        {
            if (p * p > u)
                break;
            if (u % p == 0)
            {
                while (maxp % p == 0)
                    maxp /= p;
                dfs(u / p, x, fu - 1, fx);
            }
        }
        if (maxp != 1)
            dfs(u / maxp, x, fu - 1, fx);
    }

    void solve(void)
    {
        cin >> n;
        a.resize(n + 1);
        for (int i = 1; i <= n; ++i)
            cin >> a[i];

        gen_graph();

        pd.build();
        auto [f, w] = pd.run(s, t);
        cout << -w << '\n';
    }
} s;

int main(void)
{
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    euler();
    s.solve();
}