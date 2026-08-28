#include <bits/stdc++.h>
using namespace std;

// 乘法表
int main(void)
{
    int n;
    cin >> n;
    // i: 第几行
    for (int i = 1; i <= n; ++i)
    {
        // j: 第几个
        for (int j = 1; j <= i; ++j)
        {
            cout << j << " * " << i << " = " << i * j << ' ';
        }
        cout << endl;
    }
}