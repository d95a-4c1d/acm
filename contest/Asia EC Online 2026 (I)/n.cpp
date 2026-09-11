#include <iostream>
#include <vector>
using namespace std;

const int MAXN = 1000000;
vector<pair<int, int>> stkf[MAXN], stkg[MAXN];

void solve(void)
{
    int n, ans = 0;
    cin >> n;
    for (int i = 0; i <= n; ++i)
    {
        stkf[i].emplace_back(0, 0);
        stkg[i].emplace_back(0, 0);
    }
    int f = 0, g = 0;
    for (int i = 1; i <= n; ++i)
    {
        int r, y, b;
        cin >> r >> y >> b;
        f += r - y, g += r - b;
        while (stkf[f].back().first > g)
            stkf[f].pop_back();
        ans = max(ans, )
    }
}
