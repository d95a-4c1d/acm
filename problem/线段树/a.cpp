#include <cstdio>
#include <cctype>
#include <assert.h>
#include <algorithm>
#define rep(i, l, r) for(int i = l, i##e = r; i <= i##e; ++i)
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
struct vec2
{
    int t, x, k, id;
    bool operator < (const vec2 &o)
    {
        if(t != o.t) return t < o.t;
        else return x < o.x;
    }
} a[2*MAXN];
long long ans[2*MAXN];

void cdq(vec2 *begin, vec2 *end)
{
    static vec2 tmp[2*MAXN];
    vec2 *mid = begin + (end - begin) / 2;
    if(end - begin > 2) cdq(begin, mid), cdq(mid, end);
    vec2 *l = begin, *r = mid, *p = tmp;
    long long sum1 = 0, sum2 = 0;
    while(r < end)
    {
        while(l < mid && l->x <= r->x)
            sum1 += l->k, sum2 += l->k * l->x, *p++ = *l++;
        ans[r->id] += (r->x + 1) * sum1 - sum2, *p++ = *r++;
    }
    while(l < mid) *p++ = *l++;
    // assert(p - tmp == end - begin);
    copy(tmp, p, begin);
}

long long s[MAXN];

int main(void)
{
    int n = rd(), m = rd();
    rep(i, 1, n) s[i] = rd() + s[i - 1];
    int quecnt = 0;
    rep(i, 1, m)
    {
        int op = rd();
        if(op == 1)
        {
            int x = rd(), y = rd(), k = rd();
            a[i * 2 - 1] = {i, x, k, 0};
            a[i * 2] = {i, y + 1, -k, 0};
        }
        else
        {
            int x = rd(), y = rd();
            ++quecnt;
            a[i * 2 - 1] = {i, x - 1, 0, quecnt * 2 - 1};
            a[i * 2] = {i, y, 0, quecnt * 2};
            ans[quecnt * 2 - 1] = s[x - 1];
            ans[quecnt * 2] = s[y];
        }
    }
    sort(a + 1, a + 2 * m + 1);
    cdq(a + 1, a + 2 * m + 1);
    rep(i, 1, quecnt)
        printf("%lld\n", ans[2 * i] - ans[2 * i - 1]);
    return 0;
}