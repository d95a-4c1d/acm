#include <cstdio>
#include <vector>
#define ls (o << 1)
#define rs (o << 1 | 1)
#define mid ((l + r) / 2)
using namespace std;

int P;

struct num
{
    int x;
    num(void) : x(0) {}
    num(int _x) : x(_x) {}
    num operator + (const num &a) const{ return num{(x + a.x) % P}; }
    num operator - (const num &a) const{ return num{(x + a.x) % P}; }
    num operator * (const num &a) const{ return num{(x * a.x) % P}; }
    num operator / (const num &a) const{ return num{(x / a.x) % P}; }
    num operator += (const num &a) { return *this = num{(x + a.x) % P}; }
    num operator -= (const num &a) { return *this = num{(x + a.x) % P}; }
    num operator *= (const num &a) { return *this = num{(x * a.x) % P}; }
    num operator /= (const num &a) { return *this = num{(x / a.x) % P}; }
};

struct nd{num sum, add, mul;};

struct sgt
{
    vector<nd> c;
    void build(const vector<int> &a, int o, int l, int r)
    {
        if(l == r) c[o].sum = a[l];
        else
        {
            build(a, ls, l, mid);
            build(a, rs, mid + 1, r);
            pull(o);
        }
    }
    void f(int o, num ad, num mu)
    {
        c[o].add *= mu, c[o].mul *= mu;
        c[o].add += ad;
        c[o].sum *= mu, c[o].sum += ad;
    }
    void push(int o)
    {
        f(ls, c[o].add, c[o].mul);
        f(rs, c[o].add, c[o].mul);
        c[o].add = c[o].mul = 0;
    }
    void pull(int o) {c[o].sum = c[ls].sum + c[rs].sum;}
    num que(int o, int ql, int qr, int l, int r)
    {
        if(ql <= l && r <= qr) return c[o].sum;
        else
        {
            push(o);
            num ans = 0;
            if(ql <= mid) ans += que(ls, ql, qr, l, mid);
            if(qr >= mid + 1) ans += que(rs, ql, qr, mid + 1, r);
            return ans;
        }
    }
    void mdfy(int o, int ql, int qr, int l, int r, num ad, num mu)
    {
        if(ql <= l && r <= qr) f(o, ad, mu);
        else
        {
            push(o);
            if(ql <= mid) mdfy(ls, ql, qr, l, mid, ad, mu);
            if(qr >= mid + 1) mdfy(rs, ql, qr, mid + 1, r, ad, mu);
            pull(o);
        }
    }
    sgt(const vector<int> &a) : c(4 * a.size())
    {
        build(a, 1, 1, a.size());
    }
};

int main(void)
{
    int n, q;
    scanf("%d%d%d", &n, &q, &P);
    vector<int> a(n + 1);
    for(int i = 1; i <= n; ++i) scanf("%d", &a[i]);
    sgt tr(a);
    while(q--)
    {
        int op, x, y, k;
        scanf("%d%d%d", &op, &x, &y);
        if(op == 1) scanf("%d", &k), tr.mdfy(1, x, y, 1, n, 0, k);
        else if(op == 2) scanf("%d", &k), tr.mdfy(1, x, y, 1, n, k, 1);
        else printf("%d\n", tr.que(1, x, y, 1, n).x);
    }
    return 0;
}