#include <iostream>
#include <vector>
#include <deque>
using namespace std;

class SegTree
{
    union Node
    {
        struct {const Node *ls, *rs;} inner;
        struct {int val;} leaf;
    };

    const static Node NIL;
    
    const int N;
    const vector<Node> chain;

    static vector<Node> mdfy(const Node *o, int l, int r, int d, int i, int k)
    {

        if (l == r)
        {
            vector<Node> chain(d + 1);
            chain[d].leaf.val = k;
            return chain;
        }

        if (!o)
            o = &NIL;

        vector<Node> chain;
        int mid = (l + r) / 2;
        if (i <= mid)
        {
            chain = mdfy(o->inner.ls, l, mid, d + 1, i, k);
            chain[d].inner.ls = &chain[d + 1];
            chain[d].inner.rs = o->inner.rs;
        }
        else
        {
            chain = mdfy(o->inner.rs, mid + 1, r, d + 1, i, k);
            chain[d].inner.rs = &chain[d + 1];
            chain[d].inner.ls = o->inner.ls;
        }
        return chain;
    }

    static int qry(const Node *o, int l, int r, int i)
    {
        if (l == r)
            return o ? o->leaf.val : 0;
        
        if (!o)
            o = &NIL;
        
        int mid = (l + r) / 2;
        if (i <= mid)
            return qry(o->inner.ls, l, mid, i);
        else
            return qry(o->inner.rs, mid + 1, r, i);
    }

public:
    SegTree modify(int i, int k)
    {
        return SegTree(N, mdfy(&chain[0], 1, N, 0, i, k));
    }

    int query(int i)
    {
        return qry(&chain[0], 1, N, i);
    }

    SegTree copy(void)
    {
        return SegTree(N, vector<Node>(1, chain[0]));
    }

    SegTree(int n, vector<Node> chain = vector<Node>()) : N(n), chain(chain) {}
};

const SegTree::Node SegTree::NIL = {nullptr, nullptr};

class parr
{
    deque<SegTree> root;
    
    void set(int i, int k)
    {
        root.push_back(root.back().modify(i, k));
    }

    int qry(int i)
    {
        return root.push_back(root.back().copy()), root.back().query(i);
    }
    
    struct op
    {
        parr &a;
        int i;

        op operator= (int k)
        {
            a.set(i, k);
            return *this;
        }

        operator int(void)
        {
            return a.qry(i);
        }
    };

public:
    void back(int k)
    {
        root.push_back(root[k].copy());
    }

    op operator[] (const int i)
    {
        return op{*this, i};
    }

    parr(int N) : root(1, SegTree(N)) {}
};

class disjoint
{
    parr fa, h;

public:
    void back(int k)
    {
        fa.back(k), h.back(k);
    }

    int root(int i)
    {
        return fa[i] == i ? i : root(fa[i]);
    }

    void merge(int x, int y)
    {
        int rtx = root(x), rty = root(y);
        if (h[rtx] > h[rty])
            swap(rtx, rty);
        fa[rtx] = rty;
    }

    bool query(int x, int y)
    {
        return root(x) == root(y);
    }

    disjoint(int n) : fa(n), h(n)
    {
        for (int i = 1; i <= n; ++i)
            fa[i] = i, h[i] = 1;
    }
};

int main(void)
{
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);

    int n, m;
    cin >> n >> m;
    disjoint u(n);
    
    while (m--)
    {
        int op, k, a, b;
        cin >> op;
        if (op == 1)
        {
            cin >> a >> b;
            u.merge(a, b);
        }
        else if (op == 2)
        {
            cin >> k;
            u.back(k);
        }
        else
        {
            cin >> a >> b;
            cout << u.query(a, b);
        }
    }

    return 0;
}