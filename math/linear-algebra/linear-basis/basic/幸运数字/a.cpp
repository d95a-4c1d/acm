#include <cstdio>
#include <cmath>
#include <vector>
#include <numeric>
#include <algorithm>
#include <functional>
using namespace std;
typedef unsigned long long ull;

struct base
{
    vector<ull> v;
    base(){v.reserve(64);}
    void ins(ull x)
    {
        for (ull &i : v) x = min(x, x ^ i);
        for (ull &i : v) i = min(i, i ^ x);
        if (x) v.push_back(x);
    }
    ull max(void)
    {
        return accumulate(v.begin(), v.end(), 0ull, bit_xor<>());
    }
    void mrg(const base &b)
    {
        for (ull i : b.v) ins(i);
    }
};

int main(void)
{
    // readn
    int n, lgn;
    scanf("%d", &n);
    lgn = (int)log2(n) + 1;

    // read q
    int q, x, y;
    scanf("%d", &q);

    // read g
    ull g;
    vector<vector<base>> b(n + 1, vector<base>(lgn));
    for (int i = 1; i <= n; ++i)
        scanf("%llu", &g), b[i][0].ins(g);

    // read graph
    int u, v;
    vector<vector<int>> e(n + 1);
    for (int i = 2; i <= n; ++i)
        scanf("%d%d", &u, &v),
        e[u].push_back(v),
        e[v].push_back(u);

    // generation for LCA
    vector<int> dep(n + 1);
    vector<vector<int>> fa(n + 1, vector<int>(lgn));
    function<void(int,int)> f = [&](int u, int p)
    {
        fa[u][0] = p, dep[u] = dep[p] + 1;
        for (int k = 1; k < lgn; ++k)
            fa[u][k] = fa[fa[u][k-1]][k-1],
            (b[u][k] = b[u][k-1]).mrg(b[fa[u][k-1]][k-1]);
        for (int v : e[u]) if(v != p) f(v, u);
    }; f(1, 0);

    // deal query
    while(q--)
    {
        scanf("%d%d", &x, &y);
        base ans;
        if (dep[x] < dep[y]) swap(x, y);
        for (int k = lgn - 1; ~k; --k)
            if (dep[fa[x][k]] >= dep[y])
                ans.mrg(b[x][k]), x = fa[x][k];
        if (x == y) ans.mrg(b[x][0]);
        else
        {
            for (int k = lgn - 1; ~k; --k)
                if (fa[x][k] != fa[y][k])
                    ans.mrg(b[x][k]), ans.mrg(b[y][k]),
                    x = fa[x][k], y = fa[y][k];
            ans.mrg(b[x][0]), ans.mrg(b[y][0]), ans.mrg(b[fa[x][0]][0]);
        }
        printf("%llu\n", ans.max());
    }
    return 0;
}