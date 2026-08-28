#include <cstdio>
#include <cctype>
#include <assert.h>
#include <cstring>
#include <queue>
#include <vector>
#include <utility>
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

const int MAXM = 1e5 + 5;
const int MAXN = 1e5 + 5;
struct edge
{
    int to;
    edge *nxt;
} e[MAXM], *hd[MAXN] = {nullptr}, *top = e;
int in[MAXN], n, m;

void add(int u, int v)
{
    *top = {v, hd[u]};
    ++in[v], hd[u] = top++;
}

pair<int, int> ans[MAXN], *fp = ans;
void topu(void)
{
    queue<pair<int, int>> q;
    rep(i, 1, n) if(!in[i]) q.push({i, 0});
    while(!q.empty())
    {
        auto pr = *fp++ = q.front();
        int u = pr.first, t = pr.second; q.pop();
        fore(u, v) if(!--in[v]) q.push({v, t + 1});
    }
}

void solve(void)
{
    n = rd(), m = rd();
    memset(hd + 1, 0, sizeof(int) * n);
    memset(in + 1, 0, sizeof(int) * n);
    top = e, fp = ans;
    rep(i, 1, m)
    {
        int u = rd(), v = rd();
        add(u, v);
    }
    topu();
    rep(i, 1, n) if(in[i]) return puts("Impossible!"), void();
    for(auto p = ans; p < fp; ++p)
	{
		;
	}
    printf("\n");
}

int main(void)
{
    int T = rd();
    while(T--) solve();
    return 0;
}