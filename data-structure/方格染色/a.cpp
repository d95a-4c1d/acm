#include <cstdio>
#include <cctype>
#include <algorithm>
#define int long long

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
struct nd
{
    nd *ls, *rs;
    int l, r, sum, len;
    nd *build(void);
    void push(void);
    void pull(void);
    void mdfy(int, int, int);
} pool[4*MAXN];

nd *newnd(int ql, int qr)
{
    static nd *top = pool;
    *top = {nullptr, nullptr, ql, qr, 0, 0};
    return top++;
}

int Y[4*MAXN];
struct line
{
    int x, y1, y2, k;
    bool operator < (const line &a) { return x < a.x;}
} que[24*MAXN];

void dot(int x, int y)
{
    ;
}

int main(void)
{
    ;
}


nd *nd::build(void)
{
    if(l == r) return this;
    int m = (l + r) / 2;
    ls = newnd(l, m)->build();
    rs = newnd(m, r)->build();
    return this;
}

void nd::pull(void)
{
    len = 0;
    if(sum) len = Y[r] - Y[l];
    else len = ls->len + rs->len;
}

void nd::mdfy(int ql, int qr, int k)
{
    if(qr <= Y[l] && Y[r] <= ql) return;
    if(ql <= Y[l] && Y[r] <= qr) return sum += k, void();
    ls->mdfy(ql, qr, k), rs->mdfy(ql, qr, k), pull();
}