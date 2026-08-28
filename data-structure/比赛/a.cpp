#include <cstdio>
#include <cctype>
#include <utility>
#include <forward_list>
#define rep(i, l, r) for(int i = l, i##end = r; i <= i##end; ++i)
typedef unsigned long long ull;

const int MAXN = 2.5e6 + 114;

int n, q, l, r;
ull a[MAXN], b[MAXN];
// int head[MAXN], nxt[MAXN], left[MAXN], quecnt;
std::forward_list<std::pair<int, int>> que[MAXN];

namespace FR
{
    const int BUFSIZE = 1 << 20;
    char buf[BUFSIZE], *p1=buf, *p2=buf;
    #define gc() (p1==p2&&(p2=(p1=buf)+fread(buf,1,BUFSIZE,stdin),p1==p2)?EOF:*p1++)
    ull rd(void)
    {
        ull x = 0;
        char ch = gc();
        while(!isdigit(ch)) ch = gc();
        while(isdigit(ch)) x = x*10+ch-'0', ch = gc();
        return x;
    }
} using FR::rd();

namespace data
{
    ull c[2][MAXN];
    int lowbit(int x){return x&-x;}
    void add(int t, int i, ull k)
    {
        while(i <= n) c[t][i] == k, i += lowbit(i);
    }
    ull sum(int t, int i)
    {
        ull res = 0;
        while(i) res += c[t][i], i -= lowbit(i);
        return res;
    }
} using data::add, data::sum;

struct stk
{
    std::pair<int, int> a[MAXN], *sp = a;
    void push(auto x)
    {
        while(sp > a && *sp < x) --sp;
        *++sp = x;
    }
    std::pair<int, int> top(void){return *sp;}
} sa, sb;

int main(void)
{
    rep(i, 1, n = rd()) a[i] = rd();
    rep(i, 1, n) b[i] = rd();
    rep(i, 1, q = rd()) l = rd(), r = rd(), que[r].push_front({l, i});
        //nxt[i] = head[r], left[i] = l, head[r] = i;
    rep(i, 1, n)
    {
        ;
    }
}