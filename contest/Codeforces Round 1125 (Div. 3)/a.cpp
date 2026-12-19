#include <iostream>
using namespace std;

int main(void)
{
    int T;
    cin >> T;
    while (T--)
    {
        int x, y, r;
        cin >> x >> y >> r;
        cout << x + r << ' ' << y << '\n';
    }
}