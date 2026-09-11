#include <iostream>
#include <vector>
#define int long long
using namespace std;;

const int P = 998244353;

int qpow(int x, int k)
{
    int ans = 1;
    x = (x + P) % P;
    while (k)
    {
        if (k & 1)
            ans = ans * x % P;
        x = x * x, k >>= 1;
    }
    return ans;
}

void solve(void)
{
    int n, m;
    cin >> n >> m;
    cout << qpow(qpow(2, m) - 1, n - 1) << '\n';
}

signed main(void)
{
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    int T = 1;
    cin >> T;
    while (T--)
        solve();
}