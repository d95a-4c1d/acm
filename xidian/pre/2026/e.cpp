#include <cmath>
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main(void)
{
    int n;
    cin >> n;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    vector<vector<int>> bac(1e5 + 5);
    long long ans = 0;
    for (int i = 1; i < n; ++i)
        if (a[i] != a[i + 1])
        {
            ans += abs(a[i] - a[i + 1]);
            bac[a[i]].push_back(a[i + 1]);
            bac[a[i + 1]].push_back(a[i]);
        }
    
    long long best = 0;
    for (int i = 0; i <= 1e5; ++i)
    {
        if (bac[i].empty())
            continue;
        sort(bac[i].begin(), bac[i].end());

        long long prev = 0, curr = 0;
        for (size_t j = 0; j < bac[i].size(); ++j)
            prev += abs(bac[i][j] - i);

        int pivot = bac[i][bac[i].size() / 2];
        for (size_t j = 0; j < bac[i].size(); ++j)
            curr += abs(bac[i][j] - pivot);
        best = min(best, curr - prev);
    }

    cout << ans + best;
}