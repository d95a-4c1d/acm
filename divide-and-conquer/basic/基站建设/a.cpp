#include <cmath>
#include <cfloat>
#include <cstdio>
#include <cctype>
#include <assert.h>
#include <algorithm>
#define int long long
#define rep(i, l, r) for(int i = l, i##e = r; i < i##e; ++i)
using namespace std;

namespace FR
{
    const int SIZE = 1 << 20;
    char buf[SIZE], *p1 = buf, *p2 = buf;
    #define gc() (p1==p2&&(p2=(p1=buf)+fread(buf,1,SIZE,stdin),p1==p2)?EOF:*p1++)
    int rd(void)
    {
        int x = 0;
        char ch = gc();
        while(!isdigit(ch)) ch = gc();
        while(isdigit(ch)) x = 10 * x + ch - '0', ch = gc();
        return x;
    }
} using FR::rd;
// int rd(void){int x; scanf("%lld", &x); return x;}

const int MAXN = 5e5 + 5;

struct vec4
{
    int x, r;
    double v, ans;
} a[MAXN];

template<typename T>
void qmin(T &a, const T b) {b < a && (a = b);}

void cdq(vec4 *begin, vec4 *end)
{
    if(begin + 1 == end) return;
    vec4 *mid = begin + (end - begin) / 2;
    cdq(begin, mid), cdq(mid, end);
    for(vec4 *l = begin, *r = mid; r < end; ++r)
        for(; l < mid; ++l)
        {
            double dx = (double)(r->x - l->x);
            double lr = l->r;
            double _r = (dx * dx / lr + lr) / 4.0;
            qmin(r->ans, sqrt(_r) + r->v + l->ans);
        }
}

signed main(void)
{
    int n = rd(), m0 = rd();
    rep(i, 0, n) a[i].x = rd(), a[i].r = rd(), a[i].v = (double)rd();
    a[0].ans = a[0].v;
    rep(i, 1, n) a[i].ans = DBL_MAX;
    cdq(a, a + n);
    double ans = DBL_MAX;
    rep(i, 0, n) if(a[i].x + a[i].r >= m0) qmin(ans, a[i].ans);
    return printf("%lf\n", ans), 0;
}