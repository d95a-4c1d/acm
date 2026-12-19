#include <iostream>
#include <vector>
using namespace std;

int main(void)
{
    long long n, m, k;
    cin >> n >> m >> k;

    vector<vector<long long>> a(m + 1);
    for (int i = 1; i <= k; ++i)
    {
        long long p, q;
        cin >> p >> q;
        a[p].push_back(q);
    }

    long long ans = 0;
    for (const auto &ve : a)
    {
        long long cur = 0;
        for (long long q : ve)
            cur += n - q;
        if (cur > ans)
            ans = cur;
    }

    cout << ans;
}