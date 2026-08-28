#include <iostream>
using namespace std;

// 判断 x 是否是质数
bool prime(int x)
{
    if (x == 1)
        return false;
    for (int y = 2; y < x; ++y)
        if (x % y == 0)
            return false;
    return true;
}


int main(void)
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int a;
        cin >> a;
        if (prime(a))
            cout << a << ' ';
    }
}