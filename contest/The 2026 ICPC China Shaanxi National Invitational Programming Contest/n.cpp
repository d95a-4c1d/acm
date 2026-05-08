#include <vector>
#include <algorithm>
#include <iostream>
#include <climits>
using namespace std;

class SegmentTree
{
    struct Node
    {
        int minn;
        Node *ls, *rs;
        void mntn(void)
        {
            if (ls)
                minn = min(minn, ls->minn);
            if (rs)
                minn = min(minn, rs->minn);
        }

        struct Factory
        {
            vector<Node> pool;
            Node *make(int minn, Node *ls, Node *rs)
            {
                pool.emplace_back(Node{minn, ls, rs});
                return &pool.back();
            }
            Node *make(void)
            {
                return make(INT_MAX, nullptr, nullptr);
            }
        };
    } *root;

    Node::Factory ndf;

    static constexpr Node NIL = Node{INT_MAX, nullptr, nullptr};

    void ins(Node *&o, int pos, int val, int l, int r)
    {
        if (pos < l || r < pos)
            return;
        if (!o)
            o = ndf.make();
        if (l == r)
            return o->minn = min(o->minn, val), void();
        int mid = (l + r) / 2;
        ins(o->ls, pos, val, l, mid);
        ins(o->rs, pos, val, mid + 1, r);
        o->mntn();
    }

    int qry(Node *o, int ql, int qr, int l, int r)
    {
        if (!o || qr < l || r < ql)
            return INT_MAX;
        if (ql <= l && r <= qr)
            return o->minn;
        int mid = (l + r) / 2;
        return min(qry(o->ls, ql, qr, l, mid), qry(o->rs, ql, qr, mid + 1, r));
    }

    void mygr(Node *&o, Node *p)
    {
        if (!p)
            return;
        if (!o)
            return o = p, void();
        mygr(o->ls, p->ls);
        mygr(o->rs, p->rs);
        o->mntn();
    }
};