#include <iostream>
using namespace std;

int main(void)
{
    int T;
    cin >> T;
    while (T--)
    {
        int n, a1, a2, a3;
        cin >> n >> a1 >> a2 >> a3;
        cout << n - min(min(a1, a2), a3) << '\n';
    }
}