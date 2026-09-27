#include <iostream>
#include <vector>
#include <cstring>
using namespace std;
template <typename T>
using V = vector<T>;

int main(void)
{
    int T;
    cin >> T;
    while (T--)
    {
        int n, k;
        cin >> n >> k;
        V<int> a(n + 1);
        using ll = long long;
        for (int i = 1; i <= n; ++i)
            cin >> a[i];
        ll ans = 0;
        for (int i = 1, j = n; i <= j && n - i + 1 >= k; ++i, --j)
            if (i == j || i <= k - 1)
                ans += max(a[i], a[j]);
            else
                ans += a[i] + a[j];
        cout << ans << '\n';
    }
}