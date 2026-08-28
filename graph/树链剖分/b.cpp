#include <cstdio>
#include <cctype>
#include <vector>
using namespace std;
#define rep(i, l, r) for(int i = l, i##e = r; i <= i##e; ++i)
#define fore(u, i) for(edge *i = head[u]; i; i = i->nxt)

namespace FR
{
    const int SIZE = 1 << 20;
    char buf[SIZE], *p1 =buf, *p2 = buf;
    #define gc() (p1==p2&&(p2=(p1=buf)+fread(buf,1,SIZE,stdin),p1==p2)?EOF:*p1++)
    int rd(void)
    {
        int x = 0, ch = gc();
        while(!isdigit(ch)) ch = gc();
        while(isdigit(ch)) x = 10 * x + ch - '0', ch = gc();
        return x;
    }
} using FR::rd;

const int MAXN = 1e5 + 5;
const int MAXM = 2 * MAXN;

struct edge;
struct Point
{
    Point *fa, *hson, *top;
    vector<Point*> lsons;
    int val, dfn, size, deep;
} P[MAXN];

struct edge
{
    Point *to;
    edge *nxt;
} e[MAXM], *head[MAXN], *top = e;
void add(int u, int v){*top = {P + v, head[u]}, head[u] = top++;}