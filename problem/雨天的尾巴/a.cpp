#include <iostream>
#include <functional>
#include <algorithm>
#include <forward_list>
#include <utility>
#include <array>
#include <unordered_map>
#include <set>
#define rep(i, l, r) for(int i = l, i##end = r; i <= i##end; ++i)
#define drep(i, r, l) for(int i = r, i##end = l; i >= i##end; --i)
using namespace std;
// typedef forward_list<int> fl;

const int MAXN = 2e5 + 114;

int n, m;
array<int, MAXN> deep, ans;
array<forward_list<int>, MAXN> e, addtag, subtag;
array<array<int, 20>, MAXN> fa;
void addedge(int u, int v) {e[u].push_front(v);}

void LCAinit(void)
{
    function<void(int, int)> dfs = [&dfs](int u, int p)
    {
        fa[u][0] = p, deep[u] = deep[p] + 1;
        rep(k, 1, 19) fa[u][k] = fa[fa[u][k-1]][k-1];
        for(int v : e[u]) if(v != p) dfs(v, u);
    };
    dfs(1, 1);
}

int LCA(int x, int y)
{
    if(deep[y] > deep[x]) swap(x, y);
    drep(k, 19, 0) if(deep[fa[x][k]] >= deep[y]) x = fa[x][k];
    if(x == y) return x;
    drep(k, 19, 0) if(fa[x][k] != fa[y][k])
        x = fa[x][k], y = fa[y][k];
    return fa[x][0];
}

void mdfy(int x, int y, int z)
{
    int lca = LCA(x, y);
    addtag[x].push_front(z);
    subtag[lca].push_front(z);
    addtag[y].push_front(z);
    if(lca != 1) subtag[fa[lca][0]].push_front(z);
}

struct cmp
{
    bool operator()(const pair<int, int> &a, const pair<int, int> &b) const
    {
        if(a.first == b.first) return a.second > b.second;
        else return a.first < b.first;
    }
};

void updt(
    int i,
    set<pair<int, int>, cmp> &st,
    unordered_map<int, set<pair<int, int>, cmp>::iterator> &mp,
    int sig)
{
    if(mp.count(i))
    {
        auto pr = *mp[i];
        pr.first += sig;
        st.erase(mp[i]);
        if(pr.first) mp[i] = st.insert(pr).first;
        else mp.erase(i);
    }
    else mp[i] = st.insert({sig, i}).first;
}

void m_merge(
    set<pair<int, int>, cmp> &st1,
    unordered_map<int, set<pair<int, int>, cmp>::iterator> &mp,
    const set<pair<int, int>, cmp> &st2)
{
    for(auto i : st2) updt(i.second, st1, mp, i.first);
}
array<set<pair<int, int>, cmp>, MAXN> g_st;
array<unordered_map<int, set<pair<int, int>, cmp>::iterator>, MAXN> g_mp;

void solve(void)
{
    function<void(int, int)> dfs = [&dfs](int u, int p)
    {
        set<pair<int, int>, cmp> &st = g_st[u];
        unordered_map<int, set<pair<int, int>, cmp>::iterator> &mp = g_mp[u];
        for(int v : e[u]) if(v != p) {
            dfs(v, u);
            if(st.size() > g_st[v].size()) m_merge(st, mp, g_st[v]);
            else swap(st, g_st[v]), swap(mp, g_mp[v]), m_merge(st, mp, g_st[v]);
            g_st[v].clear(), g_mp[v].clear();
        }
        for(auto i : addtag[u]) updt(i, st, mp, 1);
        for(auto i : subtag[u]) updt(i, st, mp, -1);
        if(!st.empty()) ans[u] = st.rbegin()->second;
    };
    dfs(1, 1);
}

int main(void)
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr), cout.tie(nullptr);
    rep(i, 2, (cin >> n >> m, n))
    {
        int u, v;
        cin >> u >> v, addedge(u, v), addedge(v, u);
    }
    LCAinit();
    rep(i, 1, m)
    {
        int x, y, z;
        cin >> x >> y >> z;
        mdfy(x, y, z);
    }
    solve();
    rep(i, 1, n) cout << ans[i] << '\n';
    return 0;
}