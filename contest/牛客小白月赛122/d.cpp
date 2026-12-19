#include <iostream>
#include <algorithm>
using namespace std;

int main(void)
{
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);

    int T;
    cin >> T;
    while (T--)
    {
        int x, y;
        cin >> x >> y;

        int opcnt = 0;
        while ((x | y) != y)
            x >>= 1, ++opcnt;
        
        if (x != y)
            ++opcnt;
        
        cout << opcnt << '\n';
    }
}