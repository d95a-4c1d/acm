#include <cstdio>
#include <cmath>
#include <complex>
#include <valarray>
#include <algorithm>
using namespace std;
typedef complex<double> cmpl;
typedef valarray<cmpl> poly;
const double pi = acos(-1.0), eps = 1e-6;

void FFT(poly &f, int n, int inv = 1)
{
    if (n == 1) return;
    poly f1(n / 2 + 1), f2(n / 2 + 1);
    for (int i = 0; i <= n; i += 2) f1[i/2] = f[i];
    for (int i = 1; i <= n; i += 2) f2[i/2] = f[i];
    FFT(f1, n / 2, inv), FFT(f2, n / 2, inv);
    auto ang = 2 * pi / n;
    cmpl w(1, 0), wn(cos(ang), inv * sin(ang));
    for (int i = 0; i < n / 2; ++i, w *= wn)
        f[i] = f1[i] + w * f2[i], f[i+n/2] = f1[i] - w * f2[i];
}

int rd(void) {int x; scanf("%d", &x); return x;}

int main(void)
{
    int n, m;
    scanf("%d%d", &n, &m);
    int len = 1 << max(1, (int)log2(n + m) + 1);
    poly f(len + 1), g(len + 1);
    for (int i = 0; i <= n; ++i) f[i].real(rd());
    for (int i = 0; i <= m; ++i) g[i].real(rd());
    FFT(f, len), FFT(g, len);
    poly h = f * g; FFT(h, len, -1);
    for (int i = 0; i <= n + m; ++i)
        printf("%.0lf ", h[i].real() / len + eps);
    return 0;
}