#pragma GCC optimize("Ofast")
#include <stdio.h>
#include <ctype.h>

#define gc() (p1==p2&&(p2=(p1=buf)+fread(buf,1,SIZE,stdin),p1==p2)?EOF:*p1++)
#define SIZE 1 << 10
char buf[SIZE], *p1 = buf, *p2 = buf;
void rd(int *p)
{
    *p = 0;
    char ch = gc();
    while(!isdigit(ch)) ch = gc();
    while(isdigit(ch)) *p = 10 * *p + ch - '0', ch = gc();
}

#define MAXN 101
struct edge
{
    short v;
    struct edge *nxt;
} e[MAXN], *top = e;
struct edge *head[MAXN] = {NULL};

short dfs(short u, short fa)
{
    short maxx = 0;
    for(struct edge *i = head[u]; i; i = i->nxt) if(i->v != fa)
    {
        short tmp = dfs(i->v, u);
        if(tmp > maxx) maxx = tmp;
    }
    return maxx + 1;
}

inline void add(short u, short v)
{
    struct edge a = {v, head[u]};
    *++top = a;
    head[u] = top;
}

int main(void)
{
    short V, N, i = 0;
    rd(&V), rd(&N);
    for(; i + 4 < V - 1; i += 4)
    {
        short u, v;
        rd(&u), rd(&v);
        add(u, v), add(v, u);
        rd(&u), rd(&v);
        add(u, v), add(v, u);
        rd(&u), rd(&v);
        add(u, v), add(v, u);
        rd(&u), rd(&v);
        add(u, v), add(v, u);
    }
    for(; i < V - 1; ++i)
    {
        short u, v;
        rd(&u), rd(&v);
        add(u, v), add(v, u);
    }

    short ans = dfs(0, 0);
    if(ans - 1 >= N) return printf("%d\n", N + 1), 0;
    ans += (N - ans) / 2 + 1;
    if(ans > V) ans = V;
    return printf("%d\n", ans), 0;
}