#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
using vi = vector<int>;
using vvi = vector<vi>;
#define rep(i, begin, end) for (int i = (int)(begin), i##ed = (end); i < i##ed; ++i)
#define fin(i, v) for (auto &i : v)
#define all(v) begin(v), end(v)
#define len(v) (int)(v).size()

const int MAXN = 5e5 + 5;
vi e[MAXN];
int c[MAXN], sz[MAXN], dp[MAXN];

void dfs(int u, int p)
{
    sz[u] = 1;
    erase(e[u], p);
    
    fin(v, e[u])
    dfs(v, u), sz[u] += sz[v];
    
    sort(all(e[u]), [](int v, int w) {
        return 2 * sz[v] - (dp[v] + 1) < 2 * sz[w] - (dp[w] + 1);
    });
    
    int sum = 0;
    dp[u] = u == 1 ? 2 * (sz[u] - 1) + c[u] : c[u];
    fin(v, e[u])
    {
        dp[u] = max(dp[u], sum + dp[v] + 1);
        sum += sz[v] * 2;
    }
}

int main(void)
{
    cin.tie(0)->sync_with_stdio(false);

    int n;
    cin >> n;
    rep(i, 1, n + 1)
        cin >> c[i];
    rep(i, 0, n - 1)
    {
        int u, v;
        cin >> u >> v;      
        e[u].push_back(v);
        e[v].push_back(u);
    }
    dfs(1, 1);
    cout << dp[1];
}