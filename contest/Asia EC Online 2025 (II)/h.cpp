// H. Tree Shuffling - QOJ 14321
// https://qoj.ac/contest/2524/problem/14321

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

const int INF = 0x3f3f3f3f;
const ll LINF = 0x3f3f3f3f3f3f3f3fLL;
const ll P = 998244353;

ll fact[3005];

struct Solution
{
    int n, start;
    vector<vector<int>> e;
    vector<int> cnt;

    void dfs(int u, int p, int dep)
    {
        ll ans = 0;
        ++cnt[dep];
        for (int v : e[u])
            if (v != p)
                dfs(v, u, dep + 1);
    }

    ll sol(void)
    {
        for (int i = 1; i <= n; ++i)
            dfs(i, 0, 1);
        ll ans = 1;
        for (int k = 2; k <= n; ++k)
        {
            cnt[k] /= 2;
            ans = (ans + cnt[k] * fact[k]) % P;
            ans = (ans - cnt[k] * 2 * fact[k - 1] + P) % P;
            ans = (ans + cnt[k] * fact[k - 2]) % P;
        } 
        return ans;
    }

    Solution(int n, vector<pair<int, int>> edges)
        : n(n), e(n + 1), cnt(n + 1)
    {
        for (auto [u, v] : edges)
        {
            e[u].push_back(v);
            e[v].push_back(u);
        }
    }
};

void solve(void)
{
    int n;
    cin >> n;
    vector<pair<int, int>> edges(n - 1);
    for (auto &[u, v] : edges)
        cin >> u >> v;
    Solution s(n, edges);
    cout << s.sol() << '\n';
}

int main(void)
{
    cin.tie(nullptr)->sync_with_stdio(false);
    fact[0] = 1;
    for (int i = 1; i <= 3000; ++i)
        fact[i] = fact[i - 1] * i % P;
    int T = 1;
    cin >> T;
    while (T--)
        solve();
    return 0;
}
