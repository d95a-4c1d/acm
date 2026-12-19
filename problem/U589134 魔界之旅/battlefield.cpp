#include <iostream>
#include <cmath>
using namespace std;

int sign(int x)
{
    return x < 0 ? -1 : 1;
}

int main(void)
{
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    int n;
    cin >> n;
    int x_ = 0, y_ = 0;
    while (n--)
    {
        int x, y, r;
        cin >> x >> y >> r;

        if (abs(x_ - x) >= r || abs(y_ - y) >= r)
        {
            cout << x_ << ' ' << y_ << '\n';
            continue;
        }

        if (abs(x_ - x) >= abs(y_ - y))
        {
            x_ = sign(x_ - x) * r + x;
        }
        else
        {
            y_ = sign(y_ - y) * r + y;
        }

        cout << x_ << ' ' << y_ << '\n';
    }

    return 0;
}