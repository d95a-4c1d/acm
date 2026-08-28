#include <iostream>
#include <vector>
using namespace std;

int main(void)
{
    int l, m;
    cin >> l >> m;
    vector<int> a(l + 1, 1);

    for (int i = 1; i <= m; ++i)
    {
        int u, v;
        cin >> u >> v;
        for (int j = u; j <= v; ++j)
            a[j] = 0;
    }

    int cnt = 0; // count 计数
    for (int i = 0; i <= l; ++i)
        if (a[i] == 1)
            ++cnt;
    cout << cnt;
}