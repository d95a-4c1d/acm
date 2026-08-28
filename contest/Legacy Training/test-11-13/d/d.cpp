#include <cstdio>
#include <cctype>
#include <algorithm>
#include <array>
#define int long long
using namespace std;

namespace FR
{
    const int SIZE = 1 << 20;
    char buf[SIZE], *p1 = buf, *p2 = buf;
    #define gc() (p1==p2&&(p2=(p1=buf)+fread(buf,1,SIZE,stdin),p1==p2)?EOF:*p1++)
    int rd(void)
    {
        int x = 0, ch = gc();
        while(!isdigit(ch)) ch = gc();
        while(isdigit(ch)) x = 10 * x + ch - '0', ch = gc();
        return x;
    }
} using FR::rd;
const int MAXN = 100 + 5;
const int MAXM = MAXN;
const int INF = 0x3f3f3f3f3f3f3f3f;

int n, m;
array<array<int, 2*MAXM>, 2*MAXN> a, c;

// h 行高， w 列宽 的锤子
int check(int h, int w)
{
    for(int i = 1; i <= n; ++i)
        fill(c[i].begin(), next(c[i].begin(), m + 1), 0);
    int ans = 0;
    for(int i = n; i >= h; --i)
    {
        for(int j = m; j >= w; --j)
        {
            int sum = c[i][j+1] + c[i+1][j] - c[i+1][j+1];
            int flow = sum - c[i+h][j] - c[i][j+w] + c[i+h][j+w];
            int bang = a[i][j] - flow;
            if(bang < 0) return INF;
            ans += bang, c[i][j] = bang + sum;
        }
        for(int j = w - 1; j >= 1; --j)
        {
            int sum = c[i][j+1] + c[i+1][j] - c[i+1][j+1];
            int flow = sum - c[i+h][j] - c[i][j+w] + c[i+h][j+w];
            if(a[i][j] - flow != 0) return INF;
            c[i][j] = sum;
        }
    }
    for(int i = h - 1; i >= 1; --i)
    {
        for(int j = m; j >= 1; --j)
        {
            int sum = c[i][j+1] + c[i+1][j] - c[i+1][j+1];
            int flow = sum - c[i+h][j] - c[i][j+w] + c[i+h][j+w];
            if(a[i][j] - flow != 0) return INF;
            c[i][j] = sum;
        }
    }
    return ans;
}

signed main(void)
{
    n = rd(); m = rd();
    // swap(n, m); // 转为 n行 m列
    for(int i = 1; i <= n; ++i)
        for(int j = 1; j <= m; ++j)
            a[i][j] = rd();
    int ans = INF;
    for(int h = 1; h <= n; ++h)
        for(int w = 1; w <= m; ++w)
            ans = min(ans, check(h, w));
    printf("%lld\n", ans);
    return 0;
}