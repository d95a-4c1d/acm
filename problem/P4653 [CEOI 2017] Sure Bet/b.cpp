#include <iostream>
#include <algorithm>
using namespace std;

void write(__int128_t x)
{
    if (!x)
        return;
    
    write(x / 10);
    putchar('0' + x % 10);
}

int main(void)
{
    long long n;
    cin >> n;

    __int128_t ans = 0;
    for (long long b = 1; b <= n; b *= 10)
    {
        __int128_t curr = (__int128)(n - b) * 10 * b + b;
        if (curr > ans)
            ans = curr;
    }

    write(ans);
}