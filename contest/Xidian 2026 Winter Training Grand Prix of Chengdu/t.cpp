#include <iostream>
using namespace std;

const int MAXN = 1e6 + 5;
int a[MAXN];

int main(void)
{
    int n, m;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];

    cin >> m;
    for (int i = 1; i <= m; ++i)
    {
        int x;
        cin >> x;
        cout << a[x];
    }
}