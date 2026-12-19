#include <iostream>
#include <algorithm>
#include <vector>
#include <tuple>
#include <cassert>
using namespace std;

int query(int u, int v)
{
    cout << "? " << u << ' ' << v << endl;
    int t;
    cin >> t;
    return t;
}

void answer(int ans)
{
    cout << "! " << ans << endl;
}

template <typename T>
using V = vector<T>;

template <typename T1, typename T2>
using P = pair<T1, T2>;

struct Node
{
    int ls, rs;
};

struct Tree
{
    int root, siz;
    V<Node> ns;
    bool has(int u, int v) const
    {
        return ns[u].ls == v || ns[u].rs == v;
    }
};

template <typename T, typename F>
struct Qlim
{
    T lim;
    bool has = false;
    void operator()(T x)
    {
        if (!has)
            return lim = x, void();
        if (F{}(x, lim))
            lim = x;
    }
    Qlim &cmp(Qlim &rhs)
    {
        if (!has)
            return rhs;
        if (!rhs.has)
            return *this;
        return F{}(lim, rhs.lim) ? *this : rhs;
    }
};

struct SubTree
{
    int root, siz;
    const V<Node> &ns;
    const V<bool> &bar;

    Qlim<P<int, P<int, int>>, greater<>> max2, max3;

    SubTree(int root_, const Tree &t, const V<bool> &bar_)
        : root(root_), siz(t.siz), ns(t.ns), bar(bar_) {}

    int dfs(int u, int p)
    {
        if (!u || (bar[u] && p != 0))
            return 0;
        int sizu = 1, sizl, sizr;
        sizu += sizl = dfs(ns[u].ls, u);
        sizu += sizr = dfs(ns[u].rs, u);
        int sizp = siz - sizu;

        max2({max(sizu, sizp), {p, u}});
        int ls = ns[u].ls, rs = ns[u].rs;
        if (ls && rs)
            max3({max(max(sizl, sizr), sizp + 1), {ls, rs}});

        return sizu;
    }

    pair<int, int> find(void)
    {
        dfs(root, 0);
        return max3.cmp(max2).lim.second;
    }
};

using Sub3 = tuple<SubTree, SubTree, SubTree>;
Sub3 split(const Tree &t, V<bool> &bar, pair<int, int> uv)
{
    auto [u, v] = uv;
    if (t.has(u, v))
    {
        bar[v] = true;
        return make_tuple(
            SubTree(t.root, t, bar),
            SubTree(t.root, t, bar),
            SubTree(v, t, bar));
    }
    else if (t.has(v, u))
    {
        assert(!t.has(v, u));
        bar[u] = true;
        return make_tuple(
            SubTree(t.root, t, bar),
            SubTree(t.root, t, bar),
            SubTree(u, t, bar));
    }
    else
    {
        bar[u] = bar[v] = true;
        return make_tuple(
            SubTree(u, t, bar),
            SubTree(t.root, t, bar),
            SubTree(v, t, bar));
    }
}

