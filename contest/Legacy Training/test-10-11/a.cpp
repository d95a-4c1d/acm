#include <iostream>
#define rep(i, l, r) for(int i = l, i##end = r; i <= i##end; ++i)
using namespace std;
const int p = 998244353;
const int MAXN = 200006;
//             0  1  2  3  4  5  6  7   8   9  10
int table[] = {0, 0, 1, 7, 4, 2, 0, 8, 10, 18, 22};
int p10[MAXN / 7];
int p8[MAXN / 7];

int _8(int len)
{
    return p8[len];
}

int _xek(int x, int k)
{
    return 1ll * x * p10[k] % p;
}

int solve(int n)
{
    if(n <= 10) return table[n];
    int len = (n + 6) / 7;
    if(n % 7 == 0) return (_8(len)) % p;
    if(n % 7 == 1) return (_8(len - 2) + _xek(10, len - 2)) % p;
    if(n % 7 == 2) return (_8(len - 2) + _xek(18, len - 2)) % p;
    if(n % 7 == 3) return (_8(len - 3) + _xek(200, len - 3)) % p;
    if(n % 7 == 4) return (_8(len - 2) + _xek(20, len - 2)) % p;
    if(n % 7 == 5) return (_8(len - 2) + _xek(28, len - 2)) % p;
    else           return (_8(len - 2) + _xek(68, len - 2)) % p;
}

int main(void)
{
    p10[0] = 1, p8[0] = 0;
    rep(i, 1, MAXN / 7)
        p10[i] = 1ll * p10[i-1] * 10 % p,
        p8[i] = (1ll * p8[i-1] * 10 % p + 8) % p;
    int T, n;
    cin >> T;
    while(T--) cin >> n, cout << solve(n) << endl;
    return 0;
}