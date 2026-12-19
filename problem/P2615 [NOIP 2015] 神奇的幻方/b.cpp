#include <iostream>
#include <vector>
using namespace std;

// f是倒过来输出n后面的冰雹数
void f(int n)
{
    if (n != 1)
        f(n % 2 == 0 ? n / 2 : 3 * n + 1);
    cout << n << ' ';
}

int main(void)
{
    int n;
    cin >> n;
    f(n);
}