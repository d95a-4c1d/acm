#include <iostream>
#include <vector>
using namespace std;

int main(void)
{
    int n;
    cin >> n;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; ++i)
        cin >> a[i];

    int begin = 1;
    for (int i = 1; i <= n; ++i)
    {
        if (a[i] == 0)
        {
            begin = i;
            break;
        }
    }

    long long curr = 0, ans = 0;
    for (int i = begin, cnt = 1; cnt <= n; i = i % n + 1, ++cnt)
    {
        if (a[i] == 0)
        {
            ans = max(ans, curr);
            curr = 0;
            continue;
        }

        if (a[i] % 2 == 0)
            curr += a[i] - 1;
        else
            curr += a[i];
    }

    cout << max(ans, curr);
}