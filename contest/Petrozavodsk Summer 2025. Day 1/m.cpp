#include <iostream>
#include <deque>
#include <stack>
#include <vector>
#include <algorithm>
#include <numeric>
#include <cassert>
#include <cmath>
#include <optional>
#include <memory>
using namespace std;
using ll = long long;
template <typename T>
using V = vector<T>;
template <typename T1, typename T2>
using P = pair<T1, T2>;
template <typename T>
using Opt = optional<T>;

const ll LIM = 1e18;

ll gcd(ll a, ll b) { return b ? gcd(b, a % b) : a; }

struct Node
{
    ll g;
    shared_ptr<Node> ls, rs;
    Node() : g(0), ls(nullptr), rs(nullptr) {}
    void pull(void)
    {
        if (!ls && !rs)
            return;
        if (ls && rs)
            g = gcd(ls->g, rs->g);
        if (!ls)
            g = rs->g;
        if (!rs)
            g = ls->g;
    }
};

class Tree
{
    ll l, r;
    shared_ptr<Node> root;

    void ins(shared_ptr<Node> &o, ll l, ll r, ll val)
    {
        if (!o)
            o = make_shared<Node>();
        if (l == r)
            return o->g = val, void();
        ll mid = midpoint(l, r);
        if (val <= mid)
            ins(o->ls, l, mid, val);
        else
            ins(o->rs, mid + 1, r, val);
        o->pull();
    }

    ll qry(const shared_ptr<Node> &o, ll l, ll r, ll ql, ll qr)
    {
        if (!o || qr < l || r < ql)
            return 0;
        if (ql <= l && r <= qr)
            return o->g;
        ll mid = midpoint(l, r);
        return gcd(qry(o->ls, l, mid, ql, qr), qry(o->rs, mid + 1, r, ql, qr));
    }

    optional<ll> nxt(const shared_ptr<Node> &o, ll l, ll r, ll x)
    {
        if (!o || gcd(o->g, x) == x)
            return nullopt;
        if (l == r)
            return l;
        ll mid = midpoint(l, r);
        if (auto res = nxt(o->ls, l, mid, x))
            return res;
        return nxt(o->rs, mid + 1, r, x);
    }

    shared_ptr<Node> mygr(const shared_ptr<Node> &p, const shared_ptr<Node> &q, ll l, ll r)
    {
        if (!p)
            return q;
        if (!q)
            return p;
        if (p == q || l == r)
            return p;
        auto o = make_shared<Node>();
        ll mid = midpoint(l, r);
        o->g = gcd(p->g, q->g);
        o->ls = mygr(p->ls, q->ls, l, mid);
        o->rs = mygr(p->rs, q->rs, mid + 1, r);
        return o;
    }

public:
    Tree() : l(1), r(LIM), root(nullptr) {}
    Tree(const Tree &lhs, const Tree &rhs) : l(lhs.l), r(lhs.r),
                                             root(mygr(lhs.root, rhs.root, l, r)) {}

    void ins(ll val) { ins(root, l, r, val); }
    Opt<ll> nxt(ll x) { return nxt(root, l, r, x); }
    ll qry(ll ql, ll qr) { return qry(root, l, r, ql, qr); }
};

struct Table
{
    int n, lgn;
    V<V<Tree>> f;
    V<V<ll>> g;
    Table(int n_, const V<ll> &a) : n(n_), lgn(__lg(n) + 1),
                                    f(n + 1, V<Tree>(lgn)), g(n + 1, V<ll>(lgn))
    {
        for (int i = 1; i <= n; ++i)
        {
            f[i][0].ins(a[i]);
            g[i][0] = a[i];
        }
        for (int k = 1, len = 1; k < lgn; ++k, len <<= 1)
        {
            for (int i = 1; i + 2 * len - 1 <= n; ++i)
            {
                f[i][k] = Tree(f[i][k - 1], f[i + len][k - 1]);
                g[i][k] = max(g[i][k - 1], g[i + len][k - 1]);
            }
            for (int i = max(1, n - 2 * len + 2); i <= n; ++i)
                f[i][k] = f[i][k - 1], g[i][k] = g[i][k - 1];
        }
    }
    Tree qry(int l, int r)
    {
        int k = __lg(r - l + 1), len = 1 << k;
        return Tree(f[l][k], f[r - len + 1][k]);
    }
    ll qry_max(int l, int r)
    {
        int k = __lg(r - l + 1), len = 1 << k;
        return max(g[l][k], g[r - len + 1][k]);
    }
};

int main(void)
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (!(cin >> n))
        return 0;
    V<ll> a(n + 1);
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    Table tb(n, a);
    int q;
    cin >> q;
    for (int i = 1; i <= q; ++i)
    {
        int l, r;
        cin >> l >> r;
        Tree tr = tb.qry(l, r);
        ll ans = 0;
        ll prefix_gcd = 0;
        for (Opt<ll> x = tr.nxt(prefix_gcd); x; x = tr.nxt(prefix_gcd))
        {
            ll v = x.value();
            prefix_gcd = gcd(prefix_gcd, v);
            ans = max(ans, v + gcd(tr.qry(1, v - 1), tr.qry(v + 1, LIM)));
        }
        ans = max(ans, tr.qry(1, LIM) + tb.qry_max(l, r));
        cout << ans << '\n';
    }
}