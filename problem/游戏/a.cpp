#include <cstdio>
#include <cctype>
#include <assert.h>
#include <algorithm>
#define rep(i, l, r) for(int i = l, i##e = r; i <= i##e; ++i)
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

const int INF = 0x3f3f3f3f;
const int MAXN = 1e6 + 5;

int a[MAXN], n, m, p;

namespace data
{
    int mx[MAXN][20], mn[MAXN][20];
    void init(void)
    {
        rep(i, 1, n) mx[i][0] = a[i];
        assert(n > 0);
        int sz = __lg(n);
        rep(k, 1, sz) rep(i, 1, n - (1 << k) + 1)
        {
            mx[i][k] = max(mx[i][k-1], mx[i+(1<<(k-1))][k-1]);
            mn[i][k] = min(mn[i][k-1], mn[i+(1<<(k-1))][k-1]);
        }
    }
    int quemax(int l, int r)
    {
        assert(r - l + 1 > 0);
        int k = __lg(r - l + 1), len = 1 << k;
        int ql = l, qr = r - len + 1;
        return max(mx[ql][k], mx[qr][k]);
    }
    int quemin(int l, int r)
    {
        assert(r - l + 1 > 0);
        int k = __lg(r - l + 1), len = 1 << k;
        int ql = l, qr = r - len + 1;
        return min(mn[ql][k], mn[qr][k]);
    }
} using data::quemax; using data::quemin;

int bs(int begin, int end, int k)
{
    if(begin < end)
    {
        int l = begin, r = end;
        while(l < r)
        {
            int m = (l + r) / 2;
            quemin(begin, m) < k ? r = m : l = m + 1;
        }
        return l;
    }
    else
    {
        int l = end, r = begin;
        while(l < r)
        {
            int m = (l + r + 1) / 2;
            quemax(m, begin) > k ? l = m : r = m - 1;
        }
        return l + 1;
    }
}

int main(void)
{
    n = rd(), m = rd(), p = rd();
    rep(i, 1, m)
    {
        int x = rd(), y = rd();
        a[x] = y;
    }
    data::init();
    rep(i, 1, p)
    {
        int s = rd(), t = rd();
        int l = s, r = s;
        while(t < l || r < t)
        {
            int prel = l, prer = r, fail = 0;
            if((l = bs(l, 1, r)) == prel) ++fail;
            if((r = bs(r, n, l)) == prer) ++fail;
            if(fail == 2) break;
        }
        puts(l <= t && t <= r ? "YES" : "NO");
    }
    return 0;
}