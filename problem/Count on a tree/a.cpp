#include <cstdio>
#include <assert.h>
#include <vector>
#include <algorithm>
#include <functional>
using namespace std;

int main(void)
{
    // read
    int n, m;
    scanf("%d%d", &n, &m);

    vector<int> v(n + 1);
    for (int i = 1; i <= n; ++i)
        scanf("%d", &v[i]);
    vector<int> w = v;
    sort(w.begin(), w.end());
    w.erase(unique(w.begin(), w.end()), w.end());
    int wn = w.size() - 1;
    for (int &i : v) i = lower_bound(w.begin(), w.end(), i) - w.begin();

    vector<vector<int>> e(n + 1);
    for (int i = 2; i <= n; ++i)
    {
        int u, v;
        scanf("%d%d", &u, &v);
        e[u].push_back(v);
        e[v].push_back(u);
    }

    // hld
    vector<int> fa(n + 1), sz(n + 1), mx(n + 1), dep(n + 1);
    function<void(int,int)> f1 = [&](int u, int p)
    {
        sz[u] = 1, fa[u] = p, dep[u] = dep[p] + 1;
        for (int v : e[u]) if (v != p)
            f1(v, u), sz[u] += sz[v],
            sz[v] > sz[mx[u]] && (mx[u] = v);
    }; f1(1, 0);

    int tm = 0;
    vector<int> dfn(n + 1), top(n + 1), id(n + 1);
    function<void(int,int)> f2 = [&](int u, int tp)
    {
        dfn[u] = ++tm, top[u] = tp, id[tm] = u;
        if (mx[u]) f2(mx[u], tp);
        for (int v : e[u]) v != fa[u] && v != mx[u] && (f2(v, v), 0);
    }; f2(1, 1);

    // hjt
    int tot = 0;
    vector<int> sum(n * 32), ls(n * 32), rs(n * 32);
    function<void(int,int,int)> bd = [&](int o, int l, int r)
    {
        if (l == r) return;
        int m = (l + r) / 2;
        bd(ls[o] = ++tot, l, m);
        bd(rs[o] = ++tot, m + 1, r);
    }; bd(0, 0, wn);

    vector<int> head(n + 1);
    function<void(int,int,int,int,int)> f3 = [&](int o, int p, int l, int r, int k)
    {
        sum[p] = sum[o] + 1;
        if (l == r) return;
        int m = (l + r) / 2;
        if (k <= m) rs[p] = rs[o], f3(ls[o], ls[p] = ++tot, l, m, k);
        else ls[p] = ls[o], f3(rs[o], rs[p] = ++tot, m + 1, r, k);
    }; 
    for (int i = 1; i <= n; ++i) f3(head[i-1], head[i] = ++tot, 0, wn, v[id[i]]);

    // deal
    int last = 0;
    while (m--)
    {
        int x, y, k;
        scanf("%d%d%d", &x, &y, &k);
        x ^= last;

        // get que from hld
        vector<int> add, sub;
        while (top[x] != top[y])
        {
            if (dep[top[x]] < dep[top[y]]) swap(x, y);
            add.push_back(head[dfn[x]]);
            sub.push_back(head[dfn[top[x]] - 1]);
            x = fa[top[x]];
        }
        if (dep[x] < dep[y]) swap(x, y);
        add.push_back(head[dfn[x]]);
        sub.push_back(head[dfn[y] - 1]);

        // que on hjt
        function<int(vector<int>&,vector<int>&,int,int,int)> f4 =
        [&](vector<int> &add, vector<int> &sub, int l, int r, int k)
        {
            if (l == r) return l;
            int m = (l + r) / 2;
            int ls_sum = 0;
            for (int o : add) ls_sum += sum[ls[o]];
            for (int o : sub) ls_sum -= sum[ls[o]];
            vector<int> _add = add, _sub = sub;
            if (ls_sum < k) // que rs
            {
                for (int &i : _add) i = rs[i];
                for (int &i : _sub) i = rs[i];
                return f4(_add, _sub, m + 1, r, k - ls_sum);
            }
            else // que ls
            {
                for (int &i : _add) i = ls[i];
                for (int &i : _sub) i = ls[i];
                return f4(_add, _sub, l, m, k);
            }
        };
        last = w[f4(add, sub, 0, wn, k)];
        printf("%d\n", last);
    }
    return 0;
}