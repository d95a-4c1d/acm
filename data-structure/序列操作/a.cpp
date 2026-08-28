#include <cstdio>
#include <cctype>
#include <algorithm>
#define rep(i, l, r) for(int i = l, i##e = r; i < i##e; ++i)
using namespace std;
namespace FR
{
    #define gc() (p1==p2&&(p2=(p1=buf)+fread(buf,1,SIZE,stdin),p1==p2)?EOF:*p1++)
    const int SIZE = 1 << 20;
    char buf[SIZE], *p1 = buf, *p2 = buf;
    int rd(void)
    {
        int x = 0;
        char ch = gc();
        while(!isdigit(ch)) ch = gc();
        while(isdigit(ch)) x = 10 * x + ch - '0', ch = gc();
        return x;
    }
} using FR::rd;

const int MAXN = 1e5 + 5;

namespace seg_tree
{
    struct op
    {
        bool reverse, all0, all1;
        bool exist(void) {return reverse || all0 || all1;}
        op(void) : reverse(false), all0(false), all1(false) {}
        op(bool a, bool b, bool c) : reverse(a), all0(b), all1(c) {}
        op operator + (const op &x) const 
        {
            op res = op();
            if(x.all0) res.all0 = true, res.reverse = res.all1 = false;
            if(x.all1) res.all1 = true, res.reverse = res.all0 = false;
            if(x.reverse)
            {
                if(res.all0 || res.all1) swap(res.all0, res.all1);
                else res.reverse = reverse ^ 1;
            }
            return res;
        }
        op operator += (const op &x) {return *this = *this + x;}
    };
    struct reg
    {
        int llen, rlen, len, sum;
        bool full;
        reg(int qlen, int x){llen = len = rlen = sum = qlen * x, full = x ? true : false;}
        reg(void){*this = reg(0,0);}
        reg operator + (const reg x) const
        {
            reg res;
            res.llen = full ? len + x.llen : llen;
            res.rlen = x.full ? rlen + x.len : x.rlen;
            res.len = max(len, x.len);
            res.len = max(res.len, rlen + x.llen);
            res.sum = sum + x.sum;
            res.full = full && x.full;
            return res;
        }
        reg operator += (const reg x) {return *this = *this + x;}
    } *root;
    struct nd
    {
        nd *ls, *rs;
        reg info0, info1;
        op tag;
        int l, r;
        nd *build(void);
        void f(op);
        void push(void);
        void pull(void);
        reg  que(int, int);
        void mdfy(int, int, op);
    } static pool[4*MAXN];

    static nd *newnd(int ql, int qr)
    {
        static int cnt;
        pool[cnt] = {nullptr, nullptr, reg(qr - ql + 1, 1), reg(qr - ql + 1, 0), op(), ql, qr};
        return pool + cnt++;
    }
};

int a[MAXN];

int main(void)
{
    int n = rd(), m = rd();
    rep(i, 0, n) a[i] = rd();
    seg_tree::nd *tree = seg_tree::newnd(0, n - 1)->build();
    while(m--)
    {
        int op = rd(), l = rd(), r = rd();
        switch (op)
        {
        case 0:
            tree->mdfy(l, r, seg_tree::op(false, true, false));
            break;
        case 1:
            tree->mdfy(l, r, seg_tree::op(false, false, true));
            break;
        case 2:
            tree->mdfy(l, r, seg_tree::op(true, false, false));
            break;
        case 3:
            printf("%d\n", tree->que(l, r).sum);
            break;
        case 4:
            printf("%d\n", tree->que(l, r).len);
            break;
        default:
            printf("阿米诺茨\n");
            break;
        }
    }
    return 0;
}


seg_tree::nd *seg_tree::nd::build(void)
{
    if(l == r) return info1 = reg(1, a[l]), info0 = reg(1, !a[l]), this;
    int m = (l + r) / 2;
    ls = newnd(l, m)->build(), rs = newnd(m + 1, r)->build(), pull();
    return this;
}

void seg_tree::nd::f(op k)
{
    if(k.all0) info0 = reg(r - l + 1, 1), info1 = reg(r - l + 1, 0);
    if(k.all1) info1 = reg(r - l + 1, 1), info0 = reg(r - l + 1, 0);
    if(k.reverse) swap(info0, info1);
}

void seg_tree::nd::pull(void)
{
    if(l == r) return;
    info0 = ls->info0 + rs->info0;
    info1 = ls->info1 + rs->info1;
}

void seg_tree::nd::push(void)
{
    if(l == r) return;
    if(tag.exist())
        ls->tag += tag, rs->tag += tag,
        ls->f(tag), rs->f(tag), tag = op();
}

seg_tree::reg seg_tree::nd::que(int ql, int qr)
{
    if(qr < l || r < ql) return reg();
    if(ql <= l && r <= qr) return info1;
    return push(), ls->que(ql, qr) + rs->que(ql, qr);
}

void seg_tree::nd::mdfy(int ql, int qr, op k)
{
    if(qr < l || r < ql) return;
    if(ql <= l && r <= qr) return f(k), tag += k, void();
    return push(), ls->mdfy(ql, qr, k), rs->mdfy(ql, qr, k), pull();
}