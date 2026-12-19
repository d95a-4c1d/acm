#include <cstdio>
#include <cctype>
#include <climits>
#include <algorithm>
#define int long long
using namespace std;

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

struct seg_tree
{
    struct nd
    {
        nd *ls, *rs;
        int l, r, tag, maxx;

        nd(int _l, int _r) :
            ls(nullptr), rs(nullptr),
            l(_l), r(_r), tag(0), maxx(0) {}
        ~nd(void) { delete ls, delete rs; }

        void push(void)
        {
            if(l == r) return;
            int m = (l + r) / 2;
            if(!ls) ls = new nd(l, m);
            if(!rs) rs = new nd(m + 1, r);
            ls->tag += tag, ls->maxx += tag;
            rs->tag += tag, rs->maxx += tag;
            tag = 0;
        }

        void pull(void)
        {
            if(l == r) return;
            maxx = max(ls ? ls->maxx : 0, rs ? rs->maxx : 0);
        }

        void q(int ql, int qr, int k)
        {
            if(qr < l || r < ql) return;
            if(ql <= l && r <= qr) tag += k, maxx += k;
            else push(), ls->q(ql, qr, k), rs->q(ql, qr, k), pull();
        }

        int q(int ql, int qr)
        {
            if(qr < l || r < ql) return 0;
            if(ql <= l && r <= qr) return maxx;
            else return push(), max(ls->q(ql, qr), rs->q(ql, qr));
        }
    } *rt;
    seg_tree(int l, int r) : rt(new nd(l, r)) {}
    ~seg_tree(void) { delete rt; }
    void q(int l, int r, int k) {rt->q(l, r, k);}
    int  q(int l, int r) {return rt->q(l, r);}
};

const int MAXN = 1e4 + 5;

struct query
{
    int x, y1, y2, k; // y1 <= y2
    bool operator < (const query &a) const
    {
        if(x != a.x) return x < a.x;
        return k < a.k;
    }
} a[2 * MAXN];

signed main(void)
{
    int T;
    scanf("%lld", &T);
    while(T--)
    {
        int n = rd(), w = rd(), h = rd();
        for(int i = 1; i <= n; ++i)
        {
            int x = rd(), y = rd(), l = rd();
            a[i * 2 - 1] = query{x, y, y + h - 1, l};
            a[i * 2] = query{x + w, y, y + h - 1, -l};
        }
        sort(a + 1, a + 2 * n + 1);
        int ans = 0;
        seg_tree t(0, INT_MAX);
        for(int i = 1; i <= 2 * n; ++i)
        {
            t.q(a[i].y1, a[i].y2, a[i].k);
            ans = max(ans, t.q(0, INT_MAX));
        }
        printf("%lld\n", ans);
    }
    return 0;
}