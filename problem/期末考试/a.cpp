#include <cstdio>
#include <cctype>
#include <set>
#include <algorithm>
#define int unsigned long long
#define rep(i, l, r) for(int i = l, i##e = r; i <= i##e; ++i)
#define drep(i, r, l) for(int i = r, i##e = l; i >= i##e; --i)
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

template<typename T>
void read(T &x) {x = rd();}

template<typename T, typename... args>
void read(T &x, args&... rest)
{
    x = rd();
    read(rest...);
}

const int MAXN = 1e5 + 5;
int A, B, C, n, m, t[MAXN];
multiset<int> b;
int sc[MAXN], sb[MAXN];

signed main(void)
{
    read(A, B, C, n, m);
    rep(i, 1, n) read(t[i]);
    sort(t + 1, t + n + 1);
    rep(i, 1, m) b.insert(rd());
    rep(i, 1, *b.rbegin()) sc[i] = sc[i - 1] + (lower_bound(t + 1, t + n + 1, i) - t - 1) * C;
    int ret = 0x3f3f3f3f3f3f3f3f, flow = 0;
    drep(i, *b.rbegin(), 1)
    {
        while(*b.rbegin() > i)
        {
            if(*b.begin() < i && A < B)
            {
                int tmp = *b.begin();
                b.erase(b.begin());
                b.insert(tmp + 1);
                tmp = *b.rbegin();
                b.erase(--b.end());
                b.insert(tmp - 1);
                flow += A;
            }
            else
            {
                int tmp = *b.rbegin();
                b.erase(--b.end());
                b.insert(tmp - 1);
                flow += B;
            }
        }
        ret = min(ret, sc[i] + flow);
    }
    return printf("%lld\n", ret), 0;
}