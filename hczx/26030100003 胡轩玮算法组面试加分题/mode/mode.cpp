#include <iostream>
#include <map>
using namespace std;

int main(void)
{
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    int n;
    cin >> n;
    map<int, int> cnt;

    for (int i = 1; i <= n; ++i)
    {
        int ai;
        cin >> ai;
        ++cnt[ai];
    }

    int maxai = 0, maxx = 0;
    for (auto [k, v] : cnt)
        if (v > maxx)
            maxai = k, maxx = v;

    cout << maxai << ' ' << maxx;
}