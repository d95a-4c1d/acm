#include <cstdio>
#include <cctype>
#include <cmath>
#include <algorithm>
#include <functional>
using namespace std;
using namespace std::placeholders;
namespace FR
{
    const int SIZE = 1 << 20;
    char buf[SIZE], *p1 = buf, *p2 = buf;
    #define gc() (p1 == p2 && (p2 = (p1 = buf) + fread(buf, 1, SIZE, stdin), p1 == p2) ? EOF : *p1++)
    template <typename T>
    void rd(T &x)
    {
        x = 0;
        int ch = gc();
        while (!isdigit(ch)) ch = gc();
        while (isdigit(ch)) x = 10 * x + ch - '0', ch = gc();
    }
}
using FR::rd;
const int MAXX = 39989;
const double eps = 1e-9;
struct seg
{
    int id;
    double k, b;
    seg(void) : id(0), k(0.0), b(0.0) {}
    seg(int ID, double K, double B) : id(ID), k(K), b(B) {}
    seg(int ID, int x0, int y0, int x1, int y1) : id(ID)
    {
        if(x0 == x1) k = 0, b = max(y0, y1);
        else
        {
            k = ((double)(y0 - y1) / (double)(x0 - x1)),
            b = (double)(y0 - k * x0);
        }
        // printf("new line: y = %lfx + %lf\n", k, b);
    }
    double operator()(double x) const { return x * k + b; }
};
bool lessthan(double p, const seg &f, const seg &g)
{
    if (f.id == 0) return true;
    if (g.id == 0) return false;
    if(abs(f(p) - g(p)) > eps) return f(p) < g(p);
    return f.id > g.id;
}
struct nd
{
    nd *ls, *rs;
    int l, r; // 闭区间
    seg f;
    void mdfy(int ql, int qr, seg g)
    {
        if (qr < l || r < ql) return;
        if (ql <= l && r <= qr)
        {
            double mid = (double)((int)(l + r) / (int)2);
            if (lessthan(mid, f, g)) swap(f, g);
            if (lessthan(l, f, g)) ls->mdfy(ql, qr, g);
            if (lessthan(r, f, g)) rs->mdfy(ql, qr, g);
            // printf("m: %d %d, newline: k:%lf, b:%lf, id:%d\n", l, r, f.k, f.b, f.id);
        }
        else ls->mdfy(ql, qr, g), rs->mdfy(ql, qr, g);
    }
    seg que(int x)
    {
        // printf("q: %d %d\n", l, r);
        if (x < l || r < x) return seg(0, 0.0, 0.0);
        if (l == r) return f;
        seg res = max({ls->que(x), rs->que(x), f}, bind(lessthan, x, _1, _2));
        // printf("q: %d %d, ansline: k:%lf, b:%lf, id:%d, f(x):%lf\n", l, r, res.k, res.b, res.id, res(x));
        return res;
    }
    nd *build(void);
} pool[4 * MAXX], *top = pool;

nd *newnd(int ql, int qr)
{
    *top = {nullptr, nullptr, ql, qr, seg()};
    return top++;
}

nd *nd::build(void)
{
    if (l == r) return this;
    int mid = (l + r) / 2;
    ls = newnd(l, mid)->build();
    rs = newnd(mid + 1, r)->build();
    return this;
}

int lst;
void getque(int &x) { x = (x + lst - 1) % MAXX + 1; }
void getmdfy(int &x0, int &y0, int &x1, int &y1)
{
    x0 = (x0 + lst - 1) % MAXX + 1;
    x1 = (x1 + lst - 1) % MAXX + 1;
    y0 = (y0 + lst - 1) % (int)1e9 + 1;
    y1 = (y1 + lst - 1) % (int)1e9 + 1;
}

int main(void)
{
    int n, op, x, x0, y0, x1, y1, cnt = 0;
    rd(n);
    nd *tree = newnd(1, MAXX)->build();
    while (n--)
    {
        if (rd(op), op)
        {
            rd(x0), rd(y0), rd(x1), rd(y1);
            getmdfy(x0, y0, x1, y1);
            // printf("%d %d %d %d\n", x0, y0, x1, y1);
            if (x0 > x1) swap(x0, x1), swap(y0, y1);
            seg g(++cnt, x0, y0, x1, y1);
            tree->mdfy(x0, x1, g);
        }
        else
        {
            rd(x), getque(x);
            // printf("%d\n", x);
            lst = tree->que(x).id;
            printf("%d\n", lst);
        }
    }
    return 0;
}

/*

(y - y1)/(x - x1) == (y - y2)/(x - x2)
(y - y1)(x - x2) == (x - x1)(y - y2)

y = (y0-y1)/(x0-x1)x + (x0y1-x1y0)/(x0-x1)
*/