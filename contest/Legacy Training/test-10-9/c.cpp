#include <cctype>
#include <cstdio>
// #include <iostream>
#include <array>
#include <algorithm>
#define rep(i, l, r) for(int i = l, i##end = (r); i <= i##end; ++i)
#define drep(i, r, l) for(int i = r, i##end = (l); i >= i##end; --i)
using namespace std;
struct Que{int l, r, k, id;};
const int MAXN = 4e6 + 5;

namespace FR
{
    const int BUFSIZE = 1 << 20;
    char buf[BUFSIZE], *p1 = buf, *p2 = buf;
    #define gc() (p1==p2&&(p2=(p1=buf)+fread(buf,1,BUFSIZE,stdin),p1==p2)?EOF:*p1++)
    long long rd(void)
    {
        long long res = 0, sig = 1;
        char ch = gc();
        while(!isdigit(ch)) if((ch = gc()) == '-') sig = -1;
        while(isdigit(ch)) res=res*10+ch-'0',ch=gc();
        return res * sig;
    }
}
using FR::rd;
int n, m;
int nxt[MAXN], last[MAXN], dlast[MAXN], a[MAXN], bac[MAXN];
long long ans[MAXN];
Que que[MAXN];
namespace data
{
    int c[MAXN];
    inline int lowbit(int x){return x&-x;}
    void add(int i, int x)
    {
        while(i <= n) c[i] += x, i += lowbit(i);
    }
    int sum(int i)
    {
        int res = 0;
        while(i) res += c[i], i -= lowbit(i);
        return res;
    }
}

long long C(int n, int m)
{
    long long res = 1;
    rep(i, 0, m - 1) res *= (n - i);
    rep(i, 2, m) res /= i;
    return res;
}

struct vec4
{
    int t, x, k, id;
} q[MAXN], *top = q;

int main(void)
{
    // ios::sync_with_stdio(false);
    // cin.tie(nullptr), cout.tie(nullptr);
    rep(i, 1, n = rd()) a[i] = rd();
    drep(i, n, 1) nxt[i] = dlast[a[i]], dlast[a[i]] = i;
    rep(i, 1, m = rd()) que[i].l = rd(), que[i].r = rd(), que[i].k = rd(), que[i].id = i;
    sort(que + 1, que + m + 1, [](const Que &a, const Que &b){return a.r < b.r;});
    int *curr = a;
    rep(i, 1, m)
    {
        while(curr - a < que[i].r)
        {
            ++curr;
            int &lst = last[*curr];
            if(++bac[*curr] > *curr)
            {
                data::add(lst + 1, 1);
                lst = nxt[lst];
                data::add(lst + 1, -1);
            }
            else if(bac[*curr] == *curr)
            {
                data::add(lst + 1, 1);
                lst = dlast[*curr];
                data::add(lst + 1, -1);
            }
        }
        ans[que[i].id] = C(data::sum(que[i].l), que[i].k);
    }
    rep(i, 1, m) printf("%lld\n", ans[i]);
}