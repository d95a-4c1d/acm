#pragma GCC optimize(2)
#include <algorithm>
#include <cstdio>
#include <cstring>
#include <iostream>
#include <queue>
#include <vector>
#define MP make_pair
#define ll long long
#define fi first
#define se second
using namespace std;

template <typename T>
void read(T& x) {
    x = 0;
    bool f = 0;
    char c = getchar();
    for (; !isdigit(c); c = getchar())
        if (c == '-')
            f = 1;
    for (; isdigit(c); c = getchar())
        x = x * 10 + (c ^ 48);
    if (f)
        x = -x;
}

template <typename F>
inline void write(F x, char ed = '\n') {
    static short st[30];
    short tp = 0;
    if (x < 0)
        putchar('-'), x = -x;
    do
        st[++tp] = x % 10, x /= 10;
    while (x);
    while (tp)
        putchar('0' | st[tp--]);
    putchar(ed);
}

template <typename T>
inline void Mx(T& x, T y) {
    x < y && (x = y);
}

template <typename T>
inline void Mn(T& x, T y) {
    x > y && (x = y);
}

const int N = 1000050;
int v[N], w[N], n, k, m, T, lim;
unsigned a, b;
void myrand(unsigned& a, unsigned& b) {
    unsigned c, d;
    c = a << 15 ^ b;
    d = c >> 15 ^ (a ^ b);
    a = c << 3 ^ d, b = ((a << 7) ^ c) >> 3;
}

void getvw(void) {
    for (int i = 1; i <= n; ++i)
        myrand(a, b), v[i] = a % 1000000000 + 1, w[i] = b % lim + 1;
}

int main() {
    freopen("backpack.in", "r", stdin);
    freopen("backpack.out", "w", stdout);
    for (read(T); T; T--) {
        read(n), read(m), read(k), read(a), read(b), read(lim), getvw();
        ll all = 0;
        vector<vector<ll> > f(k, vector<ll>(m + 1)), g(k, vector<ll>(m + 1));
        for (int i = k; i <= n; i += k) {
            for (int t = 0; t <= m; ++t)
                f[0][t] = t >= w[i] ? v[i] : 0, g[0][t] = 0;
            for (int j = 1, tw, tv; j < k; ++j) {
                f[j] = f[j - 1], g[j] = g[j - 1];
                tw = w[i - j], tv = v[i - j];
                for (int t = m; t >= tw; --t)
                    Mx(f[j][t], f[j][t - tw] + tv);
                if (i + j > n)
                    continue;
                tw = w[i + j], tv = v[i + j];
                for (int t = m; t >= tw; --t)
                    Mx(g[j][t], g[j][t - tw] + tv);
            }
            for (int l = k - 1, r = 0; i + r <= n && l >= 0; --l, ++r) {
                ll ans = 0;
                for (int t = 0; t <= m; ++t)
                    Mx(ans, f[l][t] + g[r][m - t]);
                all ^= ans;
            }
        }
        write(all);
    }
    return 0;
}

/*

3
5 20 3 1523 153 5
20 20 3 15 1585 5
1000 20 200 135 153 6

*/