#include <cstdio>
#include <cctype>
#include <cmath>
#include <cstring>
#include <algorithm>
typedef long long ll;
using namespace std;
namespace FR
{
    const int SIZE = 1 << 20;
    char buf[SIZE], *p1 = buf, *p2 = buf;
    #define gc() (p1==p2&&(p2=(p1=buf)+fread(buf,1,SIZE,stdin), p1==p2)?EOF:*p1++)
    int rd(void)
    {
        int x = 0;
        char ch = gc();
        while(!isdigit(ch)) ch = gc();
        while(isdigit(ch)) x = 10 * x + ch - '0', ch = gc();
        return x;
    }
}

const int MAXN = 2e5 + 5;
struct vec4
{
    int t, x, k, c, id;
    bool operator < (const vec4 &a) const
    {
        if(t != a.t) return t < a.t;
        return x < a.x;
    }
} a[2*MAXN], *top = a;
int sqrtn, n;
ll ans[2*MAXN];

int lowbit(int x){return x & -x;}

void add(ll *c, int size, int i, int k)
{
    ++i;
    while(i <= size) c[i] += k, i += lowbit(i);
}

ll sum(ll *c, int size, int i)
{
    ++i;
    ll ans = 0;
    while(i > 0) ans += c[i], i -= lowbit(i);
}

void cdq(vec4 *begin, vec4 *end)
{
    static vec4 tmp[2*MAXN];
    static ll c[MAXN];
    vec4 *mid = begin + (end - begin) / 2;
    if(end - begin > 2) cdq(begin, mid), cdq(mid, end);
    memset(c, 0, sqrtn * sizeof(int));
    ll suma = 0, sumc = 0;
    vec4 *l = begin, *r = mid, *p = tmp;
    while(r < end)
    {
        while(l < mid && l->x <= r->x)
        {
            suma += ((mid->x - l->x) / (l->c) + 1) * l->k;
            int j = (l->c - (mid->x - l->x) % l->c) % l->c;
            while(j < sqrtn) add(c, sqrtn, j, l->k), sumc += l->k;
            *p++ = *l++;
        }
        ans[r->id] += suma +
        sum(c, sqrtn, (r->x - mid->x) % sqrtn) +
            (r->x - mid->x) / sqrtn * sumc;
        *p++ = *r++;
    }
    while(l < mid) *p++ = *l++;
    copy(tmp, p, begin);
}