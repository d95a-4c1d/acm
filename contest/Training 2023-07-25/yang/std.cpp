#include <iostream>
using namespace std;

const int MAXN = 1e3 + 5;

int a[MAXN][MAXN];

int main(void)
{
    int n;
    cin >> n;
    a[0][0] = 1;
    for (int i = 1; i < n; ++i)
    {
        a[i][0] = 1;
        for (int j = 1; j < i + 1; ++j)
            a[i][j] = a[i - 1][j] + a[i - 1][j - 1];
    }

    for (int i = 0; i < n; ++i)
    {
        for (int j = 0; j < i + 1; ++j)
            cout << a[i][j] << " ";
        cout << endl;
    }
    return 0;
}