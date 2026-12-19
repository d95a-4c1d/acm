#include <iostream>
#include <algorithm>
using namespace std;

int main(void)
{
    long long n;
    cin >> n;

    long long right = 1;
    while (right <= n)
        right *= 10;
    right /= 10;
    if (n - right < right)
        right /= 10;
    right = max(right, 1ll);
    cout << n - right << right; 
}