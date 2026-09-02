#include <climits>
#include <iostream>
#include <array>
#include <vector>
#include <forward_list>
#define rep(i, l, r) for(int i = l, i##end = r; i <= i##end; ++i)
using namespace std;
struct edge{int v, w;};
const int MAXN = 1e3 + 5;
const int INF = 0x3f3f3f3f;

int n, k, x, y, z;
array<forward_list<edge>, MAXN> e;
void add(int u, int v, int w){e[u].push_front({v, w});}

int minn = INF;
array<array<int, MAXN>, MAXN> f;
void dfs(int u, int fa)
{
    f[u][1] = 0;
    for(auto i : e[u]) if(i.v != fa)
    {
        dfs(i.v, u);
        rep(j, 2, k) rep(t, 1, j - 1)
            f[u][j] = min(f[u][j], f[u][j - t] + f[i.v][t] + i.w);
    }
    minn = min(f[u][k], minn);
}

int main(void)
{
    rep(i, 2, (cin >> n >> k, n))
        cin >> x >> y >> z, add(x, y, z), add(y, x, z);
    rep(i, 1, n) rep(j, 1, k) f[i][j] = INF;
    dfs(1, 1);
    rep(i, 1, n) cout << i << "->" << f[i][k] << endl;
    cout << minn << endl;
}