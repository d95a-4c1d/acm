#include <iostream>
#include <map>
#include <vector>
#include <utility>
#include <algorithm>
#include <climits>

int main(void)
{
    using std::cin, std::cout;
    cin.tie(nullptr)->sync_with_stdio(false);

    int T;
    cin >> T;
    while (T--)
    {
        int n;
        cin >> n;
        std::vector<std::pair<int, int>> a(n);
        for (int i = 0; i < n; ++i)
            cin >> a[i].first, a[i].second = i + 1;
        std::sort(a.begin(), a.end());

        long long ans = 0;
        std::map<int, int> cnt1, cnt2;
        int barrier1 = INT_MIN, barrier2 = INT_MAX;
        for (auto [ai, i] : a)
        {
            if (i - ai < barrier1)
                goto fail;
            if (i + ai > barrier2)
                goto fail;
            if (i - ai != barrier1 || i + ai != barrier2)
                ++ans;
            barrier1 = std::max(barrier1, i - ai);
            barrier2 = std::min(barrier2, i + ai);
        }

        cout << ans << '\n';
        continue;
        fail:
        cout << -1 << '\n';
    }
}