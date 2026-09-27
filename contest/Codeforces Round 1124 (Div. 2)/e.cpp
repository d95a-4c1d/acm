#include <iostream>
#include <vector>
using namespace std;
template <typename T>
using V = vector<T>;
#define sz(x) (int)x.size()

struct Trr
{
    V<int> c;
    Trr(int n) : c(n + 1) {}
    int lowbit(int x) { return x & -x; }
    void add(int i, int k)
    {
        for (; i < sz(c); i += lowbit(i))
            c[i] += k;
    }
    int sum(int i)
    {
        int ans = 0;
        for (; i >= 1; i -= lowbit(i))
            ans += c[i];
        return ans;
    }
};

void solve(void)
{
    int n;
    cin >> n;
    Trr trr(n);
    V<int> p(n + 1);
    for (int i = 1; i <= n; ++i)
        cin >> p[i], trr.add(p[i], 1);
    int premin = 1e9;
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        int delta = 0;
        trr.add(p[i], -1);
        delta += trr.sum(n) - trr.sum(p[i]);
        if (p[i] < premin)
            premin = p[i];
        else
            delta += (trr.sum(p[i]) - trr.sum(premin)) * 2;
        delta += i - 1;
        ans += delta;
        cout << i << ':' << delta << '\n';
    }
    cout << ans << '\n';
}

int main(void)
{
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    int T;
    cin >> T;
    while (T--)
        solve();
}