#include <cstdio>
#include <cctype>
#include <cstring>
#include <queue>
#include <map>
#define rep(i, l, r) for(int i = l, i##e = r; i <= i##e; ++i)
#define fore(u, v) int v;for(edge *i = hd[u]; i && (v = i->to); i = i->nxt)
using namespace std;

namespace FR
{
    const int SIZE = 1 << 20;
    char buf[SIZE], *p1 = buf, *p2 = buf;
    #define gc() (p1==p2&&(p2=(p1=buf)+fread(buf,1,SIZE,stdin),p1==p2)?EOF:*p1++)
    int rd(void)
    {
        int x = 0, ch = gc();
        while(!isdigit(ch)) ch = gc();
        while(isdigit(ch)) x = 10 * x + ch - '0', ch = gc();
        return x;
    }
} using FR::rd;

const int MAXN = 2e4 + 5;
const int MAXM = 4e5 + 5;
const int INF  = 0x3f3f3f3f;

#define then &&
#define qmin(a, b) b < a then (a = b)

struct edge
{
    int to, len;
    edge *nxt;
} e[MAXM], *tot = e, *hd[MAXN];
int n, m, k;

void add(int u, int v, int w)
{
    *tot = {v, w, hd[u]};
    hd[u] = tot++;
}

int d[22][MAXN], pre[20];
bool vis[MAXN];
void gendis(void)
{
    auto dijkstra = [](int s)
    {
        memset(vis, false, sizeof(int) * (n + 5));
        priority_queue<pair<int, int>> q;
        q.push({0, s}), vis[s] = true;
        while(!q.empty())
        {
            int u = q.top().second;
            q.pop();
            if(vis[u]) continue;
            vis[u] = true;
            fore(u, v)
            {
                qmin(d[s][v], d[s][u] + i->len);
                q.push({-d[s][v], v});
            }
        }
    };
    memset(d, 0x3f, sizeof d);
    rep(s, 1, k + 1) dijkstra(s);
}

#define m(i) ((1 << i) - 1)
#define bit(i) (1 << i)
#define encode(s, i) (((s >> 1) & ~m(i)) | (s & m(i)))

int tb[1<<19][20];
int &f(int s, int i)
{
    int &it = tb[encode(s, i)][i];
    return it;
}

void dp(void)
{
    #define transfer(s, i, j) (bit(i) & s) == s && \
        (bit(j) & s) != s && \
        (s | pre[j]) == s && \
        f(s, i) + d[i][j+2] < f(s|bit(j), j) then \
        (f(s|bit(j), j) = f(s, i) + d[i][j+2]);
    memset(tb, 0x3f, sizeof tb), f(0, 1) = 0;
    rep(i, 0, k - 1) f(bit(i), i) = d[1][i+2];
    rep(s, 0, m(k)) rep(i, 0, k - 1) rep(j, 0, k - 1) transfer(s, i, j);
}

int main(void)
{
    n = rd(), m = rd(), k = rd();
    rep(i, 1, m)
    {
        int u = rd(), v = rd(), w = rd();
        add(u, v, w), add(v, u, w);
    }
    int g = rd();
    rep(i, 1, g)
    {
        int r = rd() - 2, s = rd() - 2;
        pre[s] |= (1 << r);
    }
    gendis(), dp();
    int ans = INF;
    rep(i, 0, k-1) qmin(ans, f(m(k), i) + d[i+2][n]);
    return printf("%d\n", ans), 0;
}