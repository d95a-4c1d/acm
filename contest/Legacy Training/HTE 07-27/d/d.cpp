#include <cstdio>
#include <queue>
#include <utility>
#include <cstring>

const int MAXM = 11451;
const int INF  = 0x3f3f3f3f;

int cnt;
int head[MAXM], nxt[MAXM], to[MAXM], w[MAXM];
void addedge(int u, int v, int we)
{
    nxt[++cnt] = head[u];
    to[cnt] = v;
    w[cnt] = we;
    head[u] = cnt;
}

int type[MAXM];
void addedge2(int u, int v, int we)
{
    nxt[++cnt] = head[u];
    to[cnt] = v;
    w[cnt] = we;
    head[u] = cnt;
    type[cnt] = 1;
}

;

int main(void);