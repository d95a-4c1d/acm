#include <iostream>
using namespace std;

int main(void)
{
    long long n, m, k;
    cin >> n >> m >> k;
    long double ans = 0;
    for (int i = 1; i <= k; ++i)
        ans += n + k - i;
    ans = ans * m / (n + k);
    cout << ans;
}