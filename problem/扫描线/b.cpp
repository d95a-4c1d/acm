#include <cstdio>
#include <cctype>
#include <algorithm>
#define rep(i, l, r) for(int i = l, i##e = r; i <= i##e; ++i)
using namespace std;

const int MAXN = 1e5+5;

namespace FR
{
    #define gc() (p1==p2&&(p2=(p1=buf)+fread(buf,1,SIZE,stdin),p1==p2)?EOF:*p1++)
    const int SIZE = 1 << 20;
    char buf[SIZE], *p1 = buf, *p2 = buf;
    long long rd(void)
    {
        long long x = 0;
        char ch = gc();
        while(!isdigit(ch)) ch = gc();
        while(isdigit(ch)) x = 10 * x + ch - '0', ch = gc();
        return x;
    }
} using FR::rd;

struct scanline
{
    int x, y1, y2, k;
    bool operator < (const scanline a) const { return x < a.x;}
} line[2*MAXN];
int Y[4*MAXN], n;

namespace seg_tree
{
    struct nd
    {
        nd *ls, *rs;
        int l, r, sum;
        long long len;
        nd *build(void);
        void pull(void)
        {
            len = 0;
            if(sum) len = Y[r] - Y[l];
            else if(r - l > 1) len = ls->len + rs->len;
            // printf("%d\n", len);
        }
        void mdfy(int ql, int qr, int k)
        {
            if(qr <= Y[l] || Y[r] <= ql) return;
            // printf("%d %d\n", Y[l], Y[r]);
            if(ql <= Y[l] && Y[r] <= qr) return sum += k, pull(), void();
            ls->mdfy(ql, qr, k), rs->mdfy(ql, qr, k), pull();
        }
    } pool[4*MAXN];
    static int cnt;
    static nd *newnd(int ql, int qr)
    {
        pool[cnt] = {nullptr, nullptr, ql, qr, 0, 0};
        return pool + cnt++;
    }
    nd *nd::build(void)
    {
        if(l + 1 == r) return this;
        int m = (l + r) / 2;
        ls = newnd(l, m)->build();
        rs = newnd(m, r)->build();
        return this;
    }
}
using seg_tree::newnd;
using seg_tree::nd;


int main(void)
{
    rep(i, 1, (n = rd()))
    {
        int x1 = rd(), y1 = rd(), x2 = rd(), y2 = rd();
        line[2 * i - 1] = scanline{x1, y1, y2, 1};
        line[2 * i] = scanline{x2, y1, y2, -1};
        Y[2 * i - 1] = y1, Y[2 * i] = y2;
    }
    n *= 2;
    sort(line + 1, line + n + 1), sort(Y + 1, Y + n + 1);
    int tot = unique(Y + 1, Y + n + 1) - Y - 1;
    nd *t = newnd(1, tot)->build();
    long long prex = line[1].x, prel = 0, ans = 0;
    rep(i, 1, n)
    {
        auto &l = line[i];
        ans += (l.x - prex) * prel;
        t->mdfy(l.y1, l.y2, l.k);
        prex = l.x, prel = t->len;
    }
    return printf("%lld\n", ans), 0;
}

// long long que(int ql, int qr)
// {
//     if(qr < Y[l] || Y[r] <= ql) return 0;
//     if(ql <= Y[l] && Y[r] < qr) return len;
//     return push(), ls->que(ql, qr) + rs->que(ql, qr);
// }