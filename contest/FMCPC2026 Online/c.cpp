#include <iostream>
using namespace std;

struct re
{
    int l, r;
    bool empty()
    {
        return l > r;
    }
};

re crs(re a, re b)
{
    return re{max(a.l, b.l), min(a.r, b.r)};
}

struct cp
{
    int x, y, d;
    re get_re(void)
    {
        int len = d - abs(y);
        return re{x - len, x + len};
    }
};

int main(void)
{
    cin.tie(nullptr)->sync_with_stdio(false);
    int n, k;
    cin >> n >> k;
    re run{0, k};
    int ans = 0;
    for (int i = 0; i < n; ++i)
    {
        int x, y, d;
        cin >> x >> y >> d;
        cp cur{x, y, d};
        if (!crs(run, cur.get_re()).empty())
            ++ans;
    }
    cout << ans << '\n';
}