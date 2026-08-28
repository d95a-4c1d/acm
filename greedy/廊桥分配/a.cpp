#include <cstdio>
#include <cctype>
#include <set>
#include <utility>
#include <algorithm>
#define rep(i, l, r) for(int i = l, i##e = r; i <= i##e; ++i)
using namespace std;
typedef pair<int, int> flight;
#define fi first
#define se second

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
int aans[MAXN], bans[MAXN];
flight a[MAXN], b[MAXN];

void calc(flight *f, int m, int *ans, int n)
{
    int *tmp = new int[n];
    rep(i, 0, n-1) tmp[i] = i + 1;
    set<int> available(tmp, tmp + n);
    delete tmp;
    set<flight> leave;
    for(flight *p = f; p != f + m; ++p)
    {
        auto todel = leave.upper_bound({f->first, 0});
        for(auto i = leave.begin(); i != todel; ++i)
            available.insert(i->second), leave.erase(i);
        auto it = available.begin();
        int x = *it;
        ++ans[x], leave.insert({f->second, x}), available.erase(it);
    }
    rep(i, 1, n) ans[i] += ans[i - 1];
}

int main(void)
{
    int n = rd(), m1 = rd(), m2 = rd(), l, r;
    rep(i, 0, m1 - 1) l = rd(), r = rd(), a[i] = {l, r};
    rep(i, 0, m2 - 1) l = rd(), r = rd(), b[i] = {l, r};
    sort(a, a + n), sort(b, b + n);
    calc(a, m1, aans, n), calc(b, m2, bans, n);
    int ans = 0;
    rep(i, 0, n)
    {
        printf("%d: %d, %d\n", i, aans[i], bans[i]);
        ans = max(ans, aans[i] + bans[n - i]);
    }
    return printf("%d\n", ans), 0;
}