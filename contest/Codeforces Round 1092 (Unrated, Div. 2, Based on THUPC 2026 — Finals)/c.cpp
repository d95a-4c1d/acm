#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;

const int INF = 0x3f3f3f3f;

void solve(void)
{
    int n, k, p, q;
    cin >> n >> k >> p >> q;
    vector<int> a(n + 1), sp(n + 1), sq(n + 1), f(n + 1);
    for (int i = 1; i <= n; ++i)
        sp[i] = sp[i - 1] + a[i] % p,
        sq[i] = sq[i - 1] + a[i] % q,
        f[i] = f[i - 1] + a[i];

    int jp = -1, jq = -1;
    for (int i = 1, j = i - k; i <= n; ++i, ++j)
    {
        #define trans(m) if (j##m != -1) f[i] = min(f[i], s##m[i] + f[j] - s##m[j]); if (j >= 0 && s##m[j] > s##m[j]) j##m = j
        trans(p); trans(q);
    }

    cout << f[n] << '\n';
}


int main(void)
{
    int T;
    cin >> T;
    while (T--)
        solve();     
}