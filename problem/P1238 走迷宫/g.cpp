#include <iostream>
using namespace std;

const int MAXN = 1e3 + 5;
int a[MAXN];

// a[7] = {0, 1, 1, 4, 5, 1, 4};
// n = 7, m = 3

int main(void)
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];

    int best = 0;
    for (int i = 1; i <= n - m + 1; ++i)
    {
        int sum = 0;
        for (int j = i; j <= i + m - 1; ++j)
            sum += a[j];
        if (sum > best)
            best = sum;
    }
    cout << best;
}