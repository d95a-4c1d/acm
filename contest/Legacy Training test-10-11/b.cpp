#include <cstring>
#include <iostream>
#include <array>
#define rep(i, l, r) for(auto i = l, i##end = r; i != i##end; ++i)
using namespace std;
const int MAXN = 1000050;

int v[MAXN], w[MAXN], n, k, m, T, lim;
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

int f[MAXN], df[MAXN];

int main(void)
{
    int T;
    cin >> T;
    while(T--)
    {
        cin >> n >> m >> k >> a >> b >> lim, getvw();
        rep(i, 1, n)
        {
            if(i % k == 0) memst(f, sizeof(int) * W);
        }
    }
}