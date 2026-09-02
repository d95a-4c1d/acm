#include <assert.h>
#include <cstdio>
#include <cctype>
#include <vector>
#include <algorithm>
#include <functional>
#define int long long
using namespace std;

const int rt  = 1;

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

struct edge{int to,dis;};

struct graph
{
    int n;
    vector<vector<edge>> e;
    graph(int _n) : n(_n), e(_n + 1){}
    void add(int u, int v, int w) {e[u].push_back({v,w});}
};

struct hld
{
    const graph &g;
    int tm;
    vector<int> w, id;
    vector<int> dfn, top, dis, sz, mx, fa;
    void dfs1(int u, int p)
    {
        sz[u] = 1, mx[u] = 0, fa[u] = p;
        for(const edge &i : g.e[u]) if(i.to != p)
        {
            dfs1(i.to, u), sz[u] += sz[i.to];
            if(sz[i.to] > sz[mx[u]]) mx[u] = i.to;
        }
        else dis[u] = dis[p] + i.dis;
    }
    void dfs2(int u, int _top)
    {
        top[u] = _top, dfn[u] = ++tm, w[tm] = dis[u], id[tm] = u;
        if(mx[u]) dfs2(mx[u], _top);
        for(const edge&i : g.e[u])
            if(i.to != fa[u] && i.to != mx[u]) dfs2(i.to, i.to);
    }
    hld(const graph &_g) : 
        g(_g), tm(0), w(_g.n + 1), id(_g.n + 1),
        dfn(_g.n + 1), top(_g.n + 1), dis(_g.n + 1),
        sz(_g.n + 1), mx(_g.n + 1), fa(_g.n + 1)
    { dfs1(rt, 0), dfs2(rt, rt); }
    int find(int x, int tottm) const
    {
        int target = max(dis[x] - tottm, 0ll);
        while(
            dis[top[x]] > target
                &&
            fa[top[x]] != rt
        ) x = fa[top[x]];
        int l = dfn[top[x]], r = dfn[x];
        int ans = lower_bound(
            next(w.begin(), l),
            next(w.begin(), r + 1),
            target) - w.begin();
        if(ans == 1) ++ans;
        return id[ans];
    }
};

struct army { int pos, time; };

class checker
{
private:
    const graph &g;
    const hld &tp;
    vector<bool> flag;
    int lim;
    vector<army> armlist;
    bool check(int u, int p = 0)
    {
        if(flag[u]) return true;
        if(g.e[u].size() == 1) return false;
        for(const auto &i : g.e[u])
            if(i.to != p && !check(i.to, u)) return false;
        return flag[u] = true;
    }
public:
    bool ans;
    checker(const graph &_g, const hld &_tp, const vector<int> &armpos, int _lim) :
        g(_g), tp(_tp), flag(_g.n + 1), lim(_lim)
    {
        for(const int &i : armpos)
            armlist.push_back(army{i, lim});
        for(army &i : armlist)
            i.time = lim - tp.dis[i.pos],
            i.pos = tp.find(i.pos, lim),
            i.time += tp.dis[i.pos];
        vector<pair<int, int>> todo;
        vector<army> left;
        sort(armlist.begin(), armlist.end(),
            [](const army &a, const army &b) {
                return a.time < b.time;
            }
        );
        for(const army &i : armlist)
            if(
                i.time >= 2 * tp.dis[i.pos] ||
                (i.time > tp.dis[i.pos] && check(i.pos, rt))
            ) left.push_back({i.pos, i.time - tp.dis[i.pos]});
            else flag[i.pos] = true;
        for(const edge &i : g.e[rt])
            if(!check(i.to, rt)) todo.push_back({i.dis, i.to});
        sort(left.begin(), left.end(),
            [](const army &a, const army &b) {
                return a.time > b.time;
            }
        );
        auto l = todo.begin();
        auto r = left.begin();
        for(;l != todo.end() && r != left.end();++l)
            if(l->first <= r->time)
                flag[l->second] = true, ++r;
        ans = check(rt, 0);
    }
};

signed main(void)
{
    int n;
    scanf("%lld", &n);
    graph g(n);
    int l = 0, r = 0;
    for(int i = 2; i <= n; ++i)
    {
        int u, v, w;
        scanf("%lld%lld%lld", &u, &v, &w);
        r += w, g.add(u, v, w), g.add(v, u, w);
    }
    hld tp(g);
    int m, limit = ++r;
    scanf("%lld", &m);
    vector<int> armlist(m);
    for(int &i : armlist) scanf("%lld", &i);
    while(l < r)
    {
        int m = (l + r) / 2;
        checker(g, tp, armlist, m).ans ? r = m : l = m + 1;
    }
    return printf("%lld\n", l < limit ? l : -1), 0;
}