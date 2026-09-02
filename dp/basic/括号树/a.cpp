#include <iostream>
#include <algorithm>
#include <stack>
#include <utility>
#include <forward_list>
using namespace std;

const int MAXN = 5e5 + 5;

int n;
char a[MAXN];

forward_list<int> son[MAXN];
long long f[MAXN], g[MAXN], h[MAXN], fa[MAXN];
void dfs(int u)
{
    f[u] = f[fa[u]], g[u] = g[fa[u]];
    if(a[u] == '(') g[u] = u;
    else if(g[u]) h[u] = h[fa[g[u]]] + 1, f[u] += h[u], g[u] = g[fa[g[u]]];
    for(int v : son[u]) dfs(v);
}

int main(void)
{
    cin >> n >> a + 1;
    for(int i = 2, u; i <= n; ++i)
        cin >> u, son[u].push_front(i), fa[i] = u;
    dfs(1);
    long long ans = 0;
    // for(int i = 1; i <= n; ++i) cout << f[i] << endl;
    for(int i = 1; i <= n; ++i) ans ^= 1ll * i * f[i];
    return cout << ans << endl, 0;
}

// ()()(()(()())
