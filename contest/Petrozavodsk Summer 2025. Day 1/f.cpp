#include <iostream>
#include <vector>
using namespace std;

const int MAXN = 2e5 + 5;
bool a[MAXN], b[MAXN];
int p[MAXN];

int main(void)
{
    int n;
    cin >> n;
    for (int i = 2; i <= n; ++i)
        cin >> p[i];
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        b[i] ^= a[i];
        b[p[i]] ^= a[i];
    }
    int ans = 0;
    for (int i = 1; i <= n; ++i)
        ans += b[i];
    int q;
    cin >> q;
    for (int i = 1; i <= q; ++i)
    {
        int x;
        cin >> x;
        int pre = b[x] + b[p[x]];
        b[x] ^= 1;
        if (x != 1)
            b[p[x]] ^= 1;
        int cur = b[x] + b[p[x]];
        ans += cur - pre;
        cout << ans << '\n';
    }
}
