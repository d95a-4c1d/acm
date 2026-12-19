#include <iostream>
#include <vector>
#include <algorithm>
#include <set>
#include <queue>
#define int long long
using namespace std;
template <typename T>
using V = vector<T>;
template <typename T1, typename T2>
using P = pair<T1, T2>;

const int INF = 0x3f3f3f3f3f3f3f3f;

#define all(x) x.begin(), x.end()
#define sz(x) (int)x.size()

void xor_ins(set<int> &st, int x)
{
    if (st.contains(x))
        st.erase(x);
    else
        st.insert(x);
}

V<int> diff(const V<int> &x)
{
    set<int> st;
    for (int xi : x)
    {
        xor_ins(st, xi);
        xor_ins(st, xi + 1);
    }
    return V<int>(all(st));
}

template <typename T>
void uniqueV(V<T> &a)
{
    a.erase(unique(all(a)), a.end());
}

int ijmask(int i, int j)
{
    return (1 << i) | (1 << j);
}

V<P<int, int>> gen_mask(const V<V<int>> &cost, const V<int> &c)
{
    V<P<int, int>> res;
    for (int i = 0; i < sz(c); ++i)
        for (int j = i + 1; j < sz(c); ++j)
            res.push_back({ijmask(i, j), cost[c[i]][c[j]]});
    return res;
}
V<V<int>> gen_cost(const V<int> &a, int n, const V<bool> &mask)
{
    V<V<int>> cost(n + 1);
    for (int s = 1; s <= n; ++s)
    {
        if (!mask[s])
            continue;
        V<int> dis(n + 1, INF);
        V<bool> vis(n + 1, false);
        queue<int> q;
        q.push(s), dis[s] = 0;
        while (!q.empty())
        {
            int u = q.front();
            q.pop();
            if (vis[u])
                continue;
            vis[u] = true;
            for (int ai : a)
            {
                int v1 = u + ai, v2 = u - ai;
                if (v1 <= n && dis[v1] == INF)
                    dis[v1] = dis[u] + 1, q.push(v1);
                if (v2 >= 1 && dis[v2] == INF)
                    dis[v2] = dis[u] + 1, q.push(v2);
            }
        }
        cost[s] = move(dis);
    }
    return cost;
}

int popcnt(int x, int cnt = 0)
{
    return x ? popcnt(x >> 1, cnt + (x & 1)) : cnt;
}

int dp(int k, const V<P<int, int>> &mask)
{
    const int ALL = (1 << k) - 1;
    V<int> f(ALL + 1, INF);
    f[0] = 0;
    for (int s = 0; s <= ALL; ++s)
    {
        if (popcnt(s) % 2 != 0)
            continue;
        for (auto [m, c] : mask)
            if ((s & m) == 0)
                f[s ^ m] = min(f[s ^ m], f[s] + c);
    }
    return f[ALL] == INF ? -1 : f[ALL];
}

signed main(void)
{
    int n, k, l;
    cin >> n >> k >> l;
    V<int> x(k), a(l);
    for (int &xi : x)
        cin >> xi;
    for (int &ai : a)
        cin >> ai;
    auto c = diff(x);
    V<bool> start(n + 2);
    for (int ci : c)
        start[ci] = true;
    auto cost = gen_cost(a, n + 1, start);
    auto mask = gen_mask(cost, c);
    int ans = dp(sz(c), mask);
    cout << ans << '\n';
}
