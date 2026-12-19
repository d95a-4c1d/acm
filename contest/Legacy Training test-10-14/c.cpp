#include <iostream>
#define rep(i, l, r) for(int i = l, i##e = r; i < i##e; ++i)
using namespace std;
const int MAXN = 1e3 + 5, MAXM = 3e5 + 5;
const int MAXC = 21;
int f[1<<MAXC][MAXC], dis[MAXN][MAXN];
int n, m, c;
int a[MAXN], b[MAXN];
int ans[MAXC];

void qmin(int &a, const int b){a>b&&(a=b);}

// void floyd(void)
// {
//     rep(k, 0, n) rep(i, 0, n) rep(j, 0, n)
//         qmin(dis[i][j], dis[i][k] + dis[k][j]);
// }

int popcnt(int x)
{
    int cnt = 0;
    while(x) ++cnt, x -= (x&-x);
    return cnt;
}

void dp(int source)
{
    rep(k, 0, c) f[1<<k][k] = dis[source][k] + a[source] + b[k];
    rep(s, 1, 1<<c) rep(i, 0, n)
    {
        if(i == source) qmin(ans[popcnt(s)], f[s][i]);
        rep(j, 0, n)
            if(j < c && s^(s|(1<<j))) qmin(f[s|(1<<j)][j], f[s][i]+dis[i][j]+b[j]);
            else qmin(f[s][j], f[s][i] + dis[i][j]);
    }
}

int main(void)
{
    cin >> n >> m >> c;
    memset(dis, 0x3f, sizeof dis);
    memset(ans, 0x3f, sizeof ans);
    memset(f, 0x3f, sizeof f);
    rep(i, 0, n) cin >> a[i], dis[i][i] = 0;
    rep(i, 0, c) cin >> b[i];
    rep(i, 0, m)
    {
        int u, v, w;
        cin >> u >> v >> w;
        dis[u][v] = dis[v][u] = w;
    }
    // floyd();
    rep(s, 0, n) dp(s);
    rep(i, 1, c+1) cout << ans[i] << ' ';
    return 0;
}