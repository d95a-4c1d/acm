#include <cstdio>
#include <vector>
using namespace std;
typedef long long ll;
const int MAXN = 3e5 + 5;
std::vector<int> e[MAXN];
ll f[MAXN], a[MAXN], d[MAXN];
void add(int u, int v) { e[u].push_back(v); }
ll min(ll a, ll b){return a < b ? a : b;}
void dfs1(int u, int fa)
{
    d[u] = d[fa] + 1;
    for(auto v : e[u]) if(v != fa) dfs1(v, u);
}
void dfs2(int u, int fa, int k)
{
    f[u] = 0;
    if(d[u] == k) return f[u] = a[0], void();
    ll sum = 0;
    for(auto v : e[u]) if(v != fa)
    {
        dfs2(v, u, k);
        sum += f[v];
    }
    f[u] = min(sum, a[k - d[u]]);
}

int main(void)
{
    int n;
    scanf("%d", &n);
    for(int i = 0; i < n; i++) scanf("%d", &a[i]);
    for(int i = 2; i <= n; i++)
    {
        int u, v; scanf("%d%d", &u, &v);
        add(u, v), add(v, u);
    }
    dfs1(1, 1);
    ll ans = 0;
    for(int i = 0; i < n; i++)
    {
        dfs2(1, 1, i);
        ans += f[1];
    }
    return printf("%lld\n", ans), 0;
}