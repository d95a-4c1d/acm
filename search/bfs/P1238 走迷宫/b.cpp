#include <iostream>
using namespace std;

int a[1000000 + 5];

int main(void)
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= m; ++i)
    {
        int x;
        cin >> x;
        cout << a[x];
    }
}