#include <cstdio>
#include <cctype>
#include <set>
#include <utility>
#include <algorithm>
#define int long long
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

const int MAXN = 1e5 + 5;
set<pair<int, int>> a1, a2;
int ans1[MAXN], ans2[MAXN], n, m1, m2, a, b, ans;

void solve(set<pair<int, int>> &a, int *ans)
{
    int m = a.size();
    // printf("%lld: %lld\n", 0, ans[0]);
    rep(i, 1, n)
    {
        auto it = a.begin();
        while(it != a.end())
        {
            int tmp = it->second;
            a.erase(it);
            it = a.lower_bound({tmp, 0});
        }
        ans[i] = m - a.size();
        // printf("%lld: %lld\n", i, ans[i]);
    }
}

signed main(void)
{
    n = rd(), m1 = rd(), m2 = rd();
    rep(i, 1, m1) a1.insert({rd(), rd()});
    rep(i, 1, m2) a2.insert({rd(), rd()});
    solve(a1, ans1), solve(a2, ans2);
    rep(i, 0, n) ans = max(ans, ans1[i] + ans2[n - i]);
    return printf("%lld", ans), 0;
}