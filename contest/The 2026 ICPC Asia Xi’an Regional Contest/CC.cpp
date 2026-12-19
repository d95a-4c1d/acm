#include <bits/stdc++.h>
#define int long long
using namespace std;

signed main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int T;
    cin >> T;
    while (T--)
    {
        int n, m, x, y, z;
        cin >> n >> m >> x >> y >> z;
        int N = n + 1, M = m + 1;
        vector<int> a(N), b(M), pre(M), suf(M), f(M);
        for (int i = 1; i < N; i++)
            cin >> a[i];
        for (int i = 1; i < M; i++)
            cin >> b[i];
        ;
    }
    return 0;
}