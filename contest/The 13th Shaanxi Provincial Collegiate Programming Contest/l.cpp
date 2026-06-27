#include <iostream>
using namespace std;

int main(void)
{
    int n;
    cin >> n;
    long long ans = 0;
    #define val(i, j) ((i - 1) * n + j)
    for (int i = 1; i + 1 <= n; ++i)
        ans += val(i, i) + val(i + 1, i);
    ans += val(1, n) + val(n, n);
    cout << ans;
}