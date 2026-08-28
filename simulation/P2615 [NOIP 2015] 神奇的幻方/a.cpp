#include <iostream>
using namespace std;

int a[40][40];

int main(void)
{
    int n;
    cin >> n;

    a[1][n / 2 + 1] = 1;
    int pi = 1, pj = n / 2 + 1;
    for (int k = 2; k <= n * n; ++k)
        if (pi == 1 && pj != n)
        {
            pi = n, pj = pj + 1;
            a[pi][pj] = k;
        }
        else if (pj == n && pi != 1)
        {
            pj = 1, pi = pi - 1;
            a[pi][pj] = k;
        }
        else if (pi == 1 && pj == n)
        {
            pi = pi + 1;
            a[pi][pj] = k;
        }
        else if (a[pi - 1][pj + 1] == 0)
        {
            pi = pi - 1, pj = pj + 1;
            a[pi][pj] = k;
        }
        else
        {
            pi = pi + 1;
            a[pi][pj] = k;
        }
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= n; ++j)
            cout << a[i][j] << ' ';
        cout << '\n';
    }
}