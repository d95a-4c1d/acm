#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

#define int long long
#define sz(x) (int)x.size()

const int INF = 0x3f3f3f3f3f3f3f3f;

template <typename T>
using V = vector<T>;
using vi = V<int>;
using vvi = V<vi>;

template <typename U, typename V>
using P = pair<U, V>;
using pii = P<int, int>;

void qmax(int &a, const int &b) { a = max(a, b); }

void trans(vi &f, vi &g, const vi &h)
{
    int n = sz(f), m = sz(h);
    f.resize(n + m - 1), g.resize(n + m - 1, -INF);
    for (int j = n - 1; j >= 0; --j)
    {
        for (int k = 0; k < m; ++k)
        {
            qmax(f[j + k], g[j] + h[k]);
            if (k == m - 1)
                qmax(g[j + k], g[j] + h[k]);
        }
    }
}

using G = V<V<pii>>;

struct TreeDP
{
    const G &e;
    TreeDP(const G &e_) : e(e_) {}

    vi dfs(int u, int p, int wu)
    {
        vi fu = {0, wu}, gu = {-INF, wu};
        for (auto [v, wv] : e[u])
        {
            if (v == p)
                continue;
            trans(fu, gu, dfs(v, u, wv));
        }
        fu.push_back(fu.back() + wu);
        return fu;
    }

    vi dp(void) { return dfs(1, 0, 0); }
};

void solve(void)
{
    int n;
    cin >> n;
    V<V<pii>> e(n + 1);
    int ans = 0;
    for (int i = 1; i <= n - 1; ++i)
    {
        int u, v, c;
        cin >> u >> v >> c;
        ans += 2 * c;
        e[u].push_back({v, c});
        e[v].push_back({u, c});
    }
    auto f = TreeDP(e).dp();
    for (int k = 0; k <= 2 * n - 2; ++k)
        cout << ans - f[k + 1] << ' ';
    cout << '\n';
}

signed main(void)
{
    int t;
    cin >> t;
    while (t--)
        solve();
}