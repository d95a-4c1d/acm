#include <cstdio>
#include <cctype>
#include <array>
#include <vector>
#include <functional>
using namespace std;
using namespace std::placeholders;
typedef vector<int> distances;

namespace FR
{
    const int SIZE = 1 << 20;
    char buf[SIZE], *p1 = buf, *p2 = buf;
    #define gc() (p1==p2&&(p2=(p1=buf)+fread(buf,1,SIZE,stdin),p1==p2)?EOF:*p1++)
    template<typename T>
    void rd(T &x)
    {
        x = 0; int ch = gc();
        while (!isdigit(ch)) ch = gc();
        while (isdigit(ch)) x = 10 * x + ch - '0', ch = gc();
    }
} using FR::rd;

const int MAXN = 2e5 + 5;
const int MAXM = 2 * MAXN;
const int INF = 0x3f3f3f3f;

struct edge{int to;edge * nxt;};
struct graph{edge e[MAXM], *top = e, *head[MAXN];};

void log(int x) {static int cnt; printf("log #%d: %d\n", ++cnt, x);}

void addedge(graph &g, int u, int v)
{
    *g.top = {v, g.head[u]};
    g.head[u] = g.top++;
}

distances BFS(const graph &g, const int s)
{
    static distances dis(MAXN, {INF});
    static array<bool, MAXN> vis;
    static array<int, MAXN> q;
    static int *front = q.data(), *back = q.data() - 1;

    dis[s] = 0, *++back = s;
    while (front <= back)
    {
        int u = *front++;
        for (edge *i = g.head[u]; i; i = i->nxt)
        {
            int v = i->to;
            if (vis[v]) continue;
            dis[v] = dis[u] + 1, vis[v] = true;
            *++back = v;
        }
    }
    return dis;
}

int main(void)
{
    int n, m, q, u, v, a, L;
    rd(n), rd(m), rd(q);
    graph g;
    auto add = bind(addedge, ref(g), _1, _2);
    for (int i = 1; i <= m; ++i)
    {
        rd(u), rd(v);
        add(u << 1, (v << 1) ^ 1);
        add((u << 1) ^ 1, v << 1);
        add(v << 1, (u << 1) ^ 1);
        add((v << 1) ^ 1, u << 1);
    }
    const static distances dis = BFS(g, 1 << 1);
    for (int i = 1; i <= q; ++i)
        rd(a), rd(L), puts(dis[(a << 1) ^ (L & 1)] <= L ? "Yes" : "No");
    return 0;
}