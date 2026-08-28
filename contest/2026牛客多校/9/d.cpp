#include <iostream>
#include <algorithm>
#include <vector>
#include <ranges>
#include <set>
#include <map>
using namespace std;
template <typename T>
using Vec = vector<T>;
using pii = pair<int, int>;
using mmii = multimap<int, int>;
#define all(x) begin(x), end(x)
#define sz(x) (int)(x).size()

struct DSU
{
    const int n;
    const Vec<Vec<int>> &e;
    Vec<Vec<pair<int, int>>> bac;
    Vec<int> heavy, dep;
    Vec<bool> dead;

    DSU(int n, int m, const Vec<Vec<int>> &e, Vec<Vec<pii>> bac)
        : n(n), e(e), bac(bac), heavy(n + 1), dep(n + 1), dead(m + 1) {}

    int init(int u, int p, int d)
    {
        int size = 1, heavysize = 0;
        dep[u] = d;
        for (int v : e[u])
        {
            if (v == p)
                continue;

            int vsize = init(v, u, d + 1);
            size += vsize;
            if (heavy[u] == 0 || vsize > heavysize)
                heavy[u] = v, heavysize = vsize;
        }
        return size;
    }

    void kill(mmii &a, int k)
    {
        auto [be, ed] = a.equal_range(k);
        for (auto it = be; it != ed;)
            dead[it->second] = true, it = a.erase(it);
    }

    void wash(mmii &a, mmii &b)
    {
        auto kv = a | std::views::keys;
        set<int> keys(all(kv));

        for (int k : keys)
            if (a.count(k) + b.count(k) > 1)
                kill(a, k), kill(b, k);
    }

    mmii dfs_dsu(int u, int p)
    {
        for (auto &[y, id] : bac[u])
            y += dep[u];

        mmii self(all(bac[u]));
        for (int v : e[u])
            if (v != p && v != heavy[u])
                self.merge(dfs_dsu(v, u));

        mmii res;
        if (heavy[u])
            res = dfs_dsu(heavy[u], u);
        wash(self, res);
        res.merge(self);
        return res;
    }

    Vec<bool> run(void)
    {
        init(1, 0, 0);
        dfs_dsu(1, 0);
        return dead;
    }
};

int main(void)
{
    int n, m;
    cin >> n >> m;
    Vec<Vec<int>> e(n + 1);
    for (int i = 1; i <= n - 1; ++i)
    {
        int u, v;
        cin >> u >> v;
        e[u].push_back(v);
        e[v].push_back(u);
    }

    Vec<Vec<pii>> bac(n + 1);
    for (int i = 1; i <= m; ++i)
    {
        int x, s;
        cin >> x >> s;
        bac[x].push_back(make_pair(s, i));
    }

    DSU dsu(n, m, e, bac);
    auto res = dsu.run();
    for (int i = 1; i <= m; ++i)
        cout << !res[i];
}