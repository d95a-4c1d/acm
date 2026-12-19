#include <cstdio>
#include <cctype>
#include <tuple>
#include <array>
#include <vector>
#include <algorithm>
#include <functional>
#define in :
using namespace std;
using namespace std::placeholders;
typedef long long ll;

namespace FR
{
    const int SIZE = 1 << 20;
    char buf[SIZE], *p1 = buf, *p2 = buf;
    #define gc() (p1==p2&&(p2=(p1=buf)+fread(buf,1,SIZE,stdin),p1==p2)?EOF:*p1++)
    template<typename T>
    T& rd(T &x)
    {
        x = 0;
        int ch = gc();
        while(!isdigit(ch)) ch = gc();
        while(isdigit(ch)) x = 10 * x + ch - '0', ch = gc();
        return ref(x);
    }
} using FR::rd;

const int MAXN = 1e6 + 5;
const int MAXM = 2 * MAXN;
const ll P = 1e9 + 7;

struct num
{
    ll x;
    num(ll a = 0) : x(a) {}
    num operator = (int a) {x = a; return *this;}
    #define op(xx) num operator xx (const num &a) const {return {(x xx a.x) % P};}
    op(+) op(-) op(*) op(/)
};

struct graph
{
    int n;
    vector<vector<int>> e;
    graph(void) : n(0), e() {}
    graph(int N) : n(N), e(n) {}
};
void addedge(graph &g, int u, int v){g.e[u].push_back(v);}

auto tarjan = [](const graph &g)
{
    int tm = 0, tot = 0, x;
    vector<int> dfn(g.n), low(g.n), id(g.n), stk(g.n);
    int *top = stk.data() - 1;
    function<void(int, int)> dfs1 = [&](int u, int p)
    {
        dfn[u] = low[u] = ++tm, *++top = u;
        for(int v in g.e[u]) if(v != p)
            low[u] = min(low[u], dfn[v] ? dfn[v] : (dfs1(v, u), low[v]));
        if(low[u] == dfn[u] && (++tot))
            do id[x = *top--] = tot - 1; while(x != u);
    }; dfs1(0, -1);
    graph _g(tot);
    vector<bool> vis(g.n);
    vector<int> E(tot), V(tot);
    function<void(int)> dfs2 = [&](int u)
    {
        vis[u] = true, ++V[id[u]];
        for(int v in g.e[u])
        {
            if(!vis[v]) dfs2(v);
            if(id[u] != id[v]) addedge(_g, id[u], id[v]);
            else ++E[id[u]];
        }
    }; dfs2(0);
    for(auto &i in E) i /= 2;
    return make_tuple(_g, E, V);
};

vector<num> tb(MAXM);
void _2einit(void)
{
    num curr = 1;
    for(int i = 0; i < MAXM; ++i) tb[i] = curr, curr = (curr.x << 1) % P;
}
num _2e(int k) {return tb[k];}

auto dp = [](const graph &g, const vector<int> &E, const vector<int> &V)
{
    vector<int> s(g.n);
    function<void(int, int)> dfs1 = [&](int u, int p)
    {
        s[u] = E[u];
        for(int v in g.e[u]) if(v != p)
            dfs1(v, u), s[u] += s[v] + 1;
    }; dfs1(0, -1);
    num ans = 0;
    vector<array<num, 2>> f(g.n);
    function<void(int, int)> dfs2 = [&](int u, int p)
    {
        f[u][0] = _2e(E[u]);
        f[u][1] = _2e(E[u] + V[u]) - _2e(E[u]);
        for(int v in g.e[u]) if(v != p)
        {
            dfs2(v, u);
            f[u][1] = f[u][1] * (f[v][0] * 2 + f[v][1]) + f[u][0] * f[v][1];
            f[u][0] = f[v][0] * 2 * f[u][0];
        }
        if(u != 0) ans = ans + f[u][1] * _2e(s[0] - s[u] - 1);
        else ans = ans + f[u][1];
    }; dfs2(0, -1);
    return ans;
};

int main(void)
{
    _2einit();
    int n, m, u, v;
    rd(n), rd(m);
    graph g(n);
    auto add = bind(addedge, ref(g), _1, _2);
    while(m--)
       --rd(u), --rd(v), add(u, v), add(v, u);
    graph _g;
    vector<int> E, V;
    tie(_g, E, V) = tarjan(g);
    num ans = dp(_g, E, V);
    return printf("%lld\n", ans.x), 0;
}