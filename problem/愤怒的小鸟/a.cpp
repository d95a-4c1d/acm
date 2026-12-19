#include <cstdio>
#include <cstring>
#include <algorithm>
typedef double dbl;

const int INF = 0x3f3f3f3f;
const int MAXN = 20;
const int MAXS = 1 << MAXN;
const dbl eps = 1e-9;
int gcd(int a, int b) {return b == 0 ? a : gcd(b, a % b);}

struct line
{
    dbl a, b;
    dbl operator ()(const dbl &x) {return a * x * x + b * x;}
    line(void) : a(0.0), b(0.0) {}
    line(dbl _a, dbl _b) : a(_a), b(_b) {}
    line(dbl x1, dbl y1, dbl x2, dbl y2)
    {
        a = (x2 * y1 - x1 * y2) / (x1 * x2 * (x1 - x2));
        b = (x2 * x2 * y1 - x1 * x1 * y2) / (x1 * x2 * (x2 - x1));
    }
};

int f[MAXS];
dbl x[MAXN], y[MAXN];

int main(void)
{
    int T;
    scanf("%d", &T);
    while(T--)
    {
        int n, m, U;
        scanf("%d%d", &n, &m);
        memset(f, 0x3f, sizeof(int) * (1 << n));
        for(int i = 0; i < n; ++i)
            scanf("%lf%lf", x + i, y + i);
        f[0] = 0, U = (1 << n) - 1;
        for(int S = 0; S <= U; ++S)
            for(int i = 0; i < n; ++i)
            {
                if(S & (1 << i)) continue;
                for(int j = i; j < n; ++j)
                {
                    if(S & (1 << j)) continue;
                    line l;
                    if(i == j)
                    {
                        f[S | (1 << i)] = std::min(f[S | (1 << i)], f[S] + 1);
                        continue;
                    }
                    else l = line(x[i], y[i], x[j], y[j]);
                    if(l.a >= 0) continue;
                    int s = 0;
                    for(int k = 0; k < n; ++k)
                        if(y[k] - eps < l(x[k]) && l(x[k]) < y[k] + eps) s |= 1 << k;
                    f[S | s] = std::min(f[S | s], f[S] + 1);
                }
            }
        printf("%d\n", f[U]);
    }
    return 0;
}