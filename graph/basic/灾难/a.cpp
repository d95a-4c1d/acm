#include <cmath>
#include <cctype>
#include <cstdio>
#include <vector>
using namespace std;

namespace fast_IO
{
    #define gc() (p1==p2&&(p2=(p1=buf)+fread(buf,1,SIZE,stdin),p1==p2)?EOF:*p1++)
    const int SIZE = 1 << 20;
    char buf[SIZE], *p1 = buf, *p2 = buf;
    int rd(void)
    {
        int x = 0;
        char ch = gc();
        while(!isdigit(ch)) ch = gc();
        while(isdigit(ch)) x = 10 * x + ch - '0', ch = gc();
        return x;
    }
    char obuf[SIZE], *p3 = obuf;
    #define pc(x) (p3-obuf<SIZE)?(*p3++=x):(fwrite(obuf,p3-obuf,1,stdout),p3=obuf,*p3++=x)
    void wt(const int x)
    {
        if (!x)
        {
            pc('0');
            pc('\n');
            return;
        }
        int len = 0, k1 = x, c[40];
        if (k1 < 0) k1 = -k1, pc('-');
        while (k1) c[len++] = k1 % 10 ^ 48, k1 /= 10;
        while (len--) pc(c[len]);
        pc('\n');
    }
    void flush(void) {fwrite(obuf, p3 - obuf, 1, stdout);}
}
using fast_IO::rd;
using fast_IO::wt;
using fast_IO::flush;

int main(void)
{
    // scale
    int n = rd();

    // data
    const int lgn = log2(n) + 1;
    vector<int> deg(n + 1), dep(n + 1);
    vector<vector<int>> e(n + 1),
        fa(n + 1, vector<int>(lgn, -1));

    // read
    for (int v = 1, u; v <= n; ++v)
        while (u = rd())
            e[u].push_back(v), ++deg[v];
    
    // initialize
    vector<int> q, sz(n + 1, 1);
    q.reserve(n + 1), fa[0] = vector<int>(lgn, 0);
    for (int u = 1; u <= n; ++u)
        if (!deg[u]) q.push_back(u), fa[u][0] = 0;

    // generate the tree
    for (auto it = q.begin(); it != q.end(); ++it)
    {
        int u = *it;
        dep[u] = dep[fa[u][0]] + 1;
        for (int k = 1; k < lgn; ++k)
            fa[u][k] = fa[fa[u][k-1]][k-1];
        for (int v : e[u])
        {
            if (!--deg[v]) q.push_back(v);
            if (!~fa[v][0]) fa[v][0] = u;
            else // find LCA(u, fa[v][0]) as v's father
            {
                int x = u, y = fa[v][0];
                if (dep[x] < dep[y]) swap(x, y);
                for (int k = lgn - 1; k >= 0; --k)
                    if (dep[fa[x][k]] >= dep[y])
                        x = fa[x][k];
                if (x == y) fa[v][0] = x;
                else
                {
                    for (int k = lgn - 1; k >= 0; --k)
                        if (fa[x][k] != fa[y][k])
                            x = fa[x][k], y = fa[y][k];
                    fa[v][0] = fa[x][0];
                }
            }
        }
    }

    // calculate answer
    for (auto it = q.rbegin(); it != q.rend(); ++it)
        if (fa[*it][0] != *it) sz[fa[*it][0]] += sz[*it];
    for (int i = 1; i <= n; ++i)
        wt(sz[i] - 1);
    flush();
}