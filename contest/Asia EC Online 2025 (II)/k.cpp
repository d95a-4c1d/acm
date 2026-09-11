#include <algorithm>
#include <iostream>
#include <string>
#include <utility>
#include <vector>
using namespace std;

#define rep(i, begin, end) for (int i = (int)(begin), i##ed = (int)(end); i < i##ed; ++i)
#define all(v) (v).begin(), (v).end()
#define len(v) (int)(v).size()

using ll = long long;
using pii = pair<int, int>;
using vi = vector<int>;
using vvi = vector<vi>;
using vvvi = vector<vvi>;

const int INF = 0x3f3f3f3f;
const ll P = 998244353;
const ll LINF = 0x3f3f3f3f3f3f3f3fLL;

vi knapsack(const vi &f1, const vi &f2, int max_degree = INF)
{
    if (f1.empty() || f2.empty())
        return {};
    vi g(min(len(f1) + len(f2) - 1, max_degree + 1));
    for (int i = 0; i < len(f1) && i < len(g); ++i)
        for (int j = 0; j < len(f2) && i + j < len(g); ++j)
            g[i + j] = (g[i + j] + 1ll * f1[i] * f2[j]) % P;
    return g;
}

vi attach_root(const vi &inside)
{
    vi res(len(inside) + 1);
    res[0] = 1;
    for (int i = 0; i < len(inside); ++i)
        res[i + 1] = inside[i];
    return res;
}

struct Solution
{
    int n, N, g_ans;
    vi siz, fa;
    vvi e, f;
    vvvi pf, sf;

    Solution(int n_, const vector<pair<int, int>> &edges)
        : n(n_), N(n + 1), g_ans(0), siz(N, 1), fa(N), e(N), f(N), pf(N), sf(N)
    {
        for (auto [u, v] : edges)
        {
            e[u].push_back(v);
            e[v].push_back(u);
        }

        dfs_size(1, 0);

        for (int i = 1; i <= n; ++i)
        {
            pf[i].resize(len(e[i]));
            sf[i].resize(len(e[i]));
        }

        dfs_f(1);
        calc(1, {1});
    }

    void dfs_size(int u, int p)
    {
        fa[u] = p;
        e[u].erase(remove(all(e[u]), p), e[u].end());
        for (int v : e[u])
            dfs_size(v, u), siz[u] += siz[v];
    }

    void dfs_f(int u)
    {
        vi inside = {1};
        for (int v : e[u])
            dfs_f(v), inside = knapsack(inside, f[v]);

        f[u] = attach_root(inside);
        if (e[u].empty())
            return;

        int ed = len(e[u]) - 1;
        pf[u][0] = f[e[u][0]];
        for (int i = 1; i <= ed; ++i)
            pf[u][i] = knapsack(pf[u][i - 1], f[e[u][i]]);

        sf[u][ed] = f[e[u][ed]];
        for (int i = ed - 1; i >= 0; --i)
            sf[u][i] = knapsack(sf[u][i + 1], f[e[u][i]]);
    }

    void calc(int u, const vi &g)
    {
        if (e[u].empty())
        {
            ++g_ans;
            if (g_ans == P)
                g_ans = 0;
            return;
        }
        const vi one = {1};
        const vi &children = e[u].empty() ? one : sf[u][0];
        auto sum = [](const vi &a)
        {
            int res = 0;
            for (int x : a)
                res = (res + x) % P;
            return res;
        };
        auto dominates = [](const vi &res, const vi &mx)
        {
            if (res.empty())
                return 0LL;
            vi pref = res;
            for (int i = 1; i < len(pref); ++i)
                pref[i] = (pref[i - 1] + pref[i]) % P;
            ll bad = 0;
            for (int lim = 1; lim < len(mx); ++lim)
            {
                int idx = min(lim - 1, len(pref) - 1);
                bad = (bad + 1LL * mx[lim] * pref[idx]) % P;
            }
            return bad;
        };

        int ans = 1LL * sum(children) * sum(g) % P;
        ans = (ans - dominates(children, g) + P) % P;

        for (int i = 0; i < len(e[u]); ++i)
        {
            int v = e[u][i];
            int limit = siz[v] - 1;
            vi outside(g.begin(), g.begin() + min(len(g), limit + 1));
            if (i - 1 >= 0)
                outside = knapsack(outside, pf[u][i - 1], limit);
            if (i + 1 < len(e[u]))
                outside = knapsack(outside, sf[u][i + 1], limit);
            ans = (ans - dominates(outside, f[v]) + P) % P;

            if (e[v].empty())
            {
                ++g_ans;
                if (g_ans == P)
                    g_ans = 0;
                continue;
            }

            outside = g;
            if (i - 1 >= 0)
                outside = knapsack(outside, pf[u][i - 1]);
            if (i + 1 < len(e[u]))
                outside = knapsack(outside, sf[u][i + 1]);
            calc(v, attach_root(outside));
        }

        g_ans = (g_ans + ans) % P;
    }
};

void solve(void)
{
    int T;
    cin >> T;
    while (T--)
    {
        int n;
        cin >> n;
        vector<pair<int, int>> edges(n - 1);
        for (auto &[u, v] : edges)
            cin >> u >> v;
        Solution sol(n, edges);
        cout << sol.g_ans << '\n';
    }
}

int main(void)
{
    cin.tie(nullptr)->sync_with_stdio(false);

    solve();
    return 0;
}
