#include <iostream>
#include <deque>
#include <stack>
#include <vector>
#include <algorithm>
#include <numeric>
#include <cassert>
#include <cmath>
using namespace std;
using ll = long long;
template <typename T>
using V = vector<T>;
template <typename T1, typename T2>
using P = pair<T1, T2>;

#define all(x) x.begin(), x.end()
#define SMOKE

static const ll LIM = 1e18;

ll gcd(ll a, ll b) { return b ? gcd(b, a % b) : a; }

struct Node
{
    ll g;
    Node *ls, *rs;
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

class NPool
{
    deque<Node> pool;
    stack<Node *> trash;
public:
    Node *alloc(void)
    {
        if (!trash.empty())
        {
            Node *p = trash.top();
            trash.pop();
            return p;
        }
        pool.push_back(Node());
        return &pool.back();
    }
    void release(Node *p)
    {
        trash.push(p);
    }
} pool;

class NPipe
{
    V<Node *> tmp;
public:
    Node *alloc(void)
    {
        tmp.push_back(pool.alloc());
        return tmp.back();
    }
    ~NPipe()
    {
        for (Node *p : tmp)
            pool.release(p);
    }
};

struct Tree
{
    NPipe pipe;
    Node *root;
    ll l, r;
    Tree() : root(nullptr), l(1), r(LIM) {}
    Tree(Node *p, ll l_, ll r_) : root(p), l(l_), r(r_) {}
    void ins(Node *&o, ll l, ll r, ll val)
    {
        if (!o)
            o = pipe.alloc();
        if (l == r)
            return o->g = val, void();
        ll mid = midpoint(l, r);
        if (val <= mid)
            ins(o->ls, l, mid, val);
        else
            ins(o->rs, mid + 1, r, val);
    }

    ll qry(Node *o, ll l, ll r, ll ql, ll qr)
    {
        if (qr < l || r < ql)
            return 0;
        if (ql <= l && r <= qr)
            return o->g;
        ll mid = midpoint(l, r);
        return gcd(qry(o->ls, l, mid, ql, qr), qry(o->rs, mid + 1, r, ql, qr));
    }

    Node *merge(Node *p, Node *q, ll l, ll r)
    {
        if (!p)
            return q;
        if (!q)
            return p;
        Node *o = pipe.alloc();
        ll mid = midpoint(l, r);
        o->g = gcd(p->g, q->g);
        o->ls = merge(p->ls, q->ls, l, mid);
        o->rs = merge(p->rs, q->rs, mid + 1, r);
        return o;
    }

    void ins(ll val) { ins(root, l, r, val); }
    ll qry(ll ql, ll qr) { return qry(root, l, r, ql, qr); }
};

Tree merge(const Tree &lhs, const Tree &rhs)
{
    return Tree{merge(lhs.root, rhs.root, lhs.l, rhs.r), lhs.l, lhs.r};
}

struct Table
{
    int n, lgn;
    V<V<Tree>> f;
    Table(int n_, const V<ll> &a) : n(n_), lgn(__lg(n) + 1), f(n + 1, V<Tree>(lgn))
    {
        for (int i = 1; i <= n; ++i)
            f[i][0].ins(a[i]);
        for (int k = 1, len = 1; k < lgn; ++k, len <<= 1)
        {
            for (int i = 1; i + len - 1 <= n; ++i)
                f[i][k] = merge(f[i][k - 1], f[i + len - 1][k - 1]);
            for (int i = n - len + 1; i <= n; ++i)
                f[i][k] = f[i][k - 1];
        }
    }
    Tree qry(int l, int r)
    {
        int k = __lg(r - l + 1), len = 1 << k;
        return merge(f[l][k], f[r - len + 1][k]);
    }
};

int main(void)
{
}