#include <iostream>
#include <vector>
#include <algorithm>
#define int long long
using namespace std;

const int MAXX = 1e7;
struct re {int x, t;};


struct sgt
{
    int _size = 0;
    int size(void) {return _size;}

    struct node
    {
        node *ls, *rs;
        int sum, sum2;
    } *root = nullptr;

    void pull(node *o)
    {
        o->sum = 0;
        if (o->ls)
            o->sum += o->ls->sum;
        if (o->rs)
            o->sum += o->rs->sum;
        o->sum2 = 0;
        if (o->ls)
            o->sum2 += o->ls->sum2;
        if (o->rs)
            o->sum2 += o->rs->sum2;
    }

    void _insert(int x, node *&o, int l, int r)
    {
        if (!o)
            o = new node{nullptr, nullptr, 0, 0};
        if (x < l || r < x)
            return;
        if (l == r)
            return ++o->sum, o->sum2 += l, void();
        int mid = (l + r) / 2;
        _insert(x, o->ls, l, mid);
        _insert(x, o->rs, mid + 1, r);
        pull(o);
    }

    int _kth(int k, node *o, int l, int r)
    {
        if (l == r)
            return l;
        int mid = (l + r) / 2;
        if (o->ls && k <= o->ls->sum)
            return _kth(k, o->ls, l, mid);
        else
            return _kth(k - o->ls->sum, o->rs, mid + 1, r);
    }

    int _sum(int ql, int qr, node *o, int l, int r)
    {
        if (!o || qr < l || r < ql)
            return 0;
        if (ql <= l && r <= qr)
            return o->sum2;
        int mid = (l + r) / 2;
        return _sum(ql, qr, o->ls, l, mid) + _sum(ql, qr, o->rs, mid + 1, r);
    }

    void insert(int x)
    {
        ++_size;
        _insert(x, root, 1, MAXX);
    }

    int kth(int k)
    {
        return _kth(k, root, 1, MAXX);
    }

    int sum(int ql, int qr)
    {
        if (ql > qr)
            return 0;
        return _sum(ql, qr, root, 1, MAXX);
    }
};

signed main(void)
{
    int T;
    cin >> T;
    while (T--)
    {
        int n;
        cin >> n;
        
        int workcnt = 0, prev = 0, ans = 0;
        vector<re> cur;
        sgt old;
        for (int t = 1; t <= n + 1; ++t)
        {
            string op;
            if (t <= n)
                cin >> op;
            else
                op = "W";
            if (op == "W") // Worker
            {
                // total: [prev, t)
                int L = t - prev, workcurr = 0;

                // xi in cur: [ti, t)
                sort(cur.begin(), cur.end(), [t](const re lhs, const re rhs){
                    return lhs.x * (t - lhs.t) > rhs.x * (t - rhs.t);
                });

                int p = 0, q = 1;
                while (p < cur.size() && q <= old.size() && workcurr < workcnt)
                    if (cur[p].x * (t - cur[p].t) > L * old.kth(q))
                        ans += cur[p].x * (t - cur[p].t), ++p, ++workcurr;
                    else
                        ans += L * old.kth(q), ++q, ++workcurr;
                
                while (p < cur.size() && workcurr < workcnt)
                    ans += cur[p].x * (t - cur[p].t), ++workcurr;

                int left = workcnt - workcurr;
                if (q <= old.size())
                    ans += L * old.sum(old.kth(q), old.kth(min(old.size(), q + left - 1)));
                
                ++workcnt;
                for (auto [x, _] : cur)
                    old.insert(x);
                cur.clear();
                prev = t;
            }
            else // Factory
            {
                int x;
                cin >> x;
                cur.push_back(re{x, t});
            }
        }
        cout << ans << '\n';
    }
}