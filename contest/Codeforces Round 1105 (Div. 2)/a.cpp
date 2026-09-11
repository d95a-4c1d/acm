#include <iostream>
#include <algorithm>
using namespace std;

int main(void)
{
    int T;
    cin >> T;
    while (T--)
    {
        long long n, k;
        cin >> n >> k;
        long long curr = 0, delta = 1, popcnt = 0;
        while ((curr + delta) * k <= n)
        {
            curr += delta;
            delta <<= 1;
            popcnt++;   
        }
        cout << popcnt * k + (n - curr * k) / delta << '\n';
    }
}