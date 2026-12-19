#include <iostream>
using namespace std;

int main(void)
{
    int n;
    cin >> n;

    int sum = 0;

    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= i; ++j)
        {
            sum += j;
        }
    }

    cout << sum;
    return 0;
}


int calc(int begin, int end)
{
    if (begin == end)
        return begin;

    int mid = (begin + end) / 2;
    int a = calc(begin, begin + mid);
    int b = calc(begin + mid + 1, end);
    return a + b;
}