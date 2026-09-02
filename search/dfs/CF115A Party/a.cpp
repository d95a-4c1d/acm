#include <iostream>
#include <vector>
using namespace std;

int main(void)
{
    int n;
    cin >> n;
    vector<int> fa(n + 1);
    for (int i = 1; i <= n; ++i)
        cin >> fa[i];
    int ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        int u = i, d = 0;
        while (u != -1)
            u = fa[u], ++d;
        ans = max(ans, d);
    }
    cout << ans;
}