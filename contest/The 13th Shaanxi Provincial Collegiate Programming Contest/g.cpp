#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main(void)
{
    int n;
    cin >> n;
    vector<int> a(n + 1);
    for (int i = 1 ; i <= n; ++i)
        cin >> a[i];
    if (n == 1)
        return cout << 1, 0;
    int maxx = a[1], minn = a[1];
    for (int i = 2; i <= n; ++i)
        maxx = max(maxx, a[i]), minn = min(minn, a[i]);
    int ans = 2;
    if (maxx > max(a[1], a[n]))
        ++ans;
    if (minn < min(a[1], a[n]))
        ++ans;
    cout << ans;
}