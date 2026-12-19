#include <cstdio>
#include <cctype>
#include <cmath>
#include <algorithm>
using namespace std;

namespace FR
{
    const int SIZE = 1 << 20;
    char buf[SIZE], *p1 = buf, *p2 = buf;
    #define gc() (p1==p2&&(p2=(p1=buf)+fread(buf,1,SIZE,stdin),p1==p2)?EOF:*p1++)
    template <typename T>
    void rd(T &x)
    {
        x = 0;
        int ch = gc();
        while(!isdigit(ch)) ch = gc();
        while(isdigit(ch)) x = 10 * x + ch - '0', ch = gc();
    }
} // using FR::rd;

// template <typename T>
// void rd(T &x)
// {
//     int y;
//     scanf("%d", &y);
//     x = y;
// }
const int MAXN = 1e6;
double f[MAXN], xe[MAXN], a[MAXN];

int main(void)
{
    int n, m, x0;
    scanf("%d%d%d", &n, &m, &x0);
    double x = (double)x0 * (double)(1e-5);
    // printf("%.9lf\n", x);
    xe[0] = 1.0;
    for (int i = 1; i <= n; ++i)
    {
        int _a; scanf("%d", &_a);
        a[i] = (double)_a;
        xe[i] = xe[i-1] * x;
    }
    for (int i = 1; i <= n; ++i)
        for (int j = n; j >= 1; --j)
            f[j] = max(f[j], f[j-1] + a[i] * xe[j-1]);
    for (int j = 1; j <= n; ++j)
        f[j] = max(f[j], f[j-1]);
    while (m--)
    {
        int k; scanf("%d", &k);
        printf("%.18lf\n", f[k]);
    }
    return 0;
}