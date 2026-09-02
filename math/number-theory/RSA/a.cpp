#include <iostream>
using namespace std;

const int N = 1e6 + 5, M = 1e6 + 5;
int a[N][M];

int main(void)
{
    int k, n, m;
    for (int i = 1; i <= k; ++i)
        for (int j = 1; j <= n; ++j)
            cin >> a[i][j];
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        cin >> x >> y;
        cout << a[x][y] << endl;
    }
    return 0;
}