#include <iostream>
#include <vector>
#include <cstring>
using namespace std;
template <typename T>
using V = vector<T>;

int type[16] = {1, 3, 3, 1, 3, 2, 1, 3, 3, 1, 2, 3, 1, 3, 3, 1};

int main(void)
{
    int T;
    cin >> T;
    while (T--)
    {
        int n, q;
        cin >> n >> q;
        V<int> a(n + 1);
        int cnt[4] = {0, 0, 0, 0};
        for (int i = 1; i <= n; ++i)
        {
            cin >> a[i];
            ++cnt[type[a[i]]];
        }
        #define ans (cnt[1] + cnt[2])
        cout << ans << ' ';
        for (int i = 1; i <= q; ++i)
        {
            int p, x;
            cin >> p >> x;
            --cnt[type[a[p]]];
            ++cnt[type[x]];
            a[p] = x;
            cout << ans << ' ';
        }
        cout << '\n';
    }
}