#include <iostream>
using namespace std;

int main(void)
{
    int t;
    cin >> t;
    while (t--)
    {
        long long x, y;
        cin >> x >> y;
        cout << (y / x == 2 ? "NO" : "YES") << '\n';
    }
}