#include <bits/stdc++.h>
using namespace std;

int main(void)
{
    int n, sum = 0, a, i = 0;
    cin >> n;
    while (i < n)
    {
        cin >> a;
        sum += a;
        i++;
    }
    cout << sum;
}