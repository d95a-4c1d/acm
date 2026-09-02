#include <cstdio>
#include <cctype>
#include <utility>
typedef long long ll;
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

const int MAXN = 1e6 + 5;
const int INF = 0x3f3f3f3f;
struct nd{int x, con1, con2;} a[MAXN], *tot = a;
std::pair<int, nd*> stk1[MAXN], *top1 = stk1, stk2[MAXN], *top2 = stk2;

int main(void)
{
    int n = rd();
    ll ans = 0;
    while(n--) tot++->x = rd();
    *top1 = {INF, a - 1}, *top2 = {-1, a - 1};
    for(auto p = a; p < tot; ++p)
    {
        while(top1->first < p->x && --top1);
        p->con1 = p - top1->second;
        while(top2->first > p->x && --top2);
        p->con2 = p - top2->second;
        *++top1 = {p->x, p}, *++top2 = {p->x, p};
    }
    top1 = stk1, top2 = stk2;
    *top1 = {INF, tot}, *top2 = {-1, tot};
    for(auto p = tot - 1; p >= a; --p)
    {
        while(top1->first <= p->x && --top1);
        while(top2->first >= p->x && --top2);
        ans += ((ll)p->con1 * (top1->second - p) - (ll)p->con2 * (top2->second - p)) * p->x;
        *++top1 = {p->x, p}, *++top2 = {p->x, p};
    }
    return printf("%lld\n", ans), 0;
}