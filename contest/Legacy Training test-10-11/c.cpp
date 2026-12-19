#include <cctype>
#include <cstdio>
#include <array>
#include <functional>
#define rep(i, l, r) for(int i = l, i##end = r; i <= i##end; ++i)
#define fore(v, u) for(int v##i = head[u], v; v = to[v##i], v##i; v##i = nxt[v##i])
using namespace std;
const int MAXN = 1e6 + 5;

namespace FR
{
    const int BUFSIZE = 1 << 20;
    char buf[BUFSIZE], *p1=buf, *p2=buf;
    #define gc() (p1==p2&&(p2=(p1=buf)+fread(buf,1,BUFSIZE,stdin),p1==p2)?EOF:*p1++)
    int rd(void)
    {
        char ch = gc();
        int res = 0;
        while(!isdigit(ch)) ch = gc();
        while(isdigit(ch)) res=res*10+ch-'0',ch=gc();
        return res;
    }
} using FR::rd;

int n, m, q, u, v, s, t, cnt;
array<int, MAXN> color, idx, head, flag;
array<int, 2*MAXN> nxt, to;
void add(int u, int v)
{nxt[++cnt] = head[u]; head[u] = cnt; to[cnt] = v;}
void find_block(void)
{
    int s = 1;
    function<void(int)> dfs = [&dfs, &s](int u)
    {
        idx[u] = s; fore(v, u)
            if(!color[v]) color[v] = color[u] ^ 3, dfs(v);
            else if(color[v] == color[u]) flag[s] = 1;
    };
    for(; s <= n; ++s) if(!idx[s]) color[s] = 1, dfs(s);
}
int main(void)
{
    rep(i, 1, (n = rd(), m = rd(), m)) u = rd(), v = rd(), add(u, v), add(v, u);
    find_block();
    rep(i, 1, (q = rd()))
    {
        s = rd(), t = rd();
        if(idx[s] != idx[t]) printf("-1");
        else if(s == t) printf("0");
        else if(flag[idx[s]] || color[s] ^ color[t]) printf("1");
        else printf("2");
        printf("\n");
    }
    return 0;
}