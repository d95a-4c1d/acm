#include <cstdio>
#include <vector>
#include <algorithm>
#define mid ((l + r) / 2)
#define int long long
using namespace std;

struct re
{
    int d, p, l;
    bool operator < (const re &x) const
    {
        if(d != x.d) return d > x.d;
        if(p != x.p) return p < x.p;
        return l < x.l;
    }
};

struct hjt
{
    struct nd
    {
        nd *ls, *rs;
        int l, r, cst = 0, lim = 0;
        void mntn(void)
        {
            if(ls && rs)
                lim = ls->lim + rs->lim,
                cst = ls->cst + rs->cst;
        }
        nd(int ql, int qr) : l(ql), r(qr) {}
        nd *build(void)
        {
            if(l < r)
            {
                ls = (new nd(l, mid))->build();
                rs = (new nd(mid + 1, r))->build();
            }
            return this;
        }
        int que(int L) const
        {
            if(l == r) return l * L;
            if(ls->lim >= L) return ls->que(L);
            return ls->cst + rs->que(L - ls->lim);
        }
        nd *mdfy(int p, int L) const
        {
            nd *m = new nd(*this);
            if(l == r) m->cst += p * L, m->lim += L;
            else if(p <= mid) m->ls = ls->mdfy(p, L), m->rs = rs;
            else m->ls = ls, m->rs = rs->mdfy(p, L);
            return m->mntn(), m;
        }
        // ~nd(void) {delete ls, delete rs, ls = nullptr, rs = nullptr;}
    };
    vector<nd*> hd;
    hjt(const vector<re> &a) : hd(a.size() + 1)
    {
        auto top = hd.begin();
        *top++ = (new nd(1, (int)1e5))->build();
        for(const re &i : a)
            *top++ = (*(top-1))->mdfy(i.p, i.l);
    }
    // ~hjt(void) {for(nd *&i : hd) delete i;}
};

signed main(void)
{
    int n, m;
    scanf("%lld%lld", &n, &m);
    vector<re> a(n);
    for(re &i : a) scanf("%lld%lld%lld", &i.d, &i.p, &i.l);
    sort(a.begin(), a.end());
    hjt tr(a);
    while(m--)
    {
        int g, L;
        scanf("%lld%lld", &g, &L);
        int l = 1, r = n;
        auto check = [&tr, g, L](int x) {
            return tr.hd[x]->que(L) <= g && tr.hd[x]->lim >= L;
        };
        while(l < r) check(mid) ? r = mid : l = mid + 1;
        if(check(l)) printf("%lld\n", a[l-1].d);
        else printf("-1\n");
    }
    return 0;
}