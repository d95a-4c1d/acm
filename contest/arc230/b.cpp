#include <iostream>
#include <vector>
using namespace std;
template<typename T>
using V = vector<T>;
template<typename T1, typename T2>
using P = pair<T1, T2>;
const int INF = 0x3f3f3f3f;

struct Solution
{
    int n, N;
    V<int> x, y, a, b;

    bool chmax(int l, int r)
    {
        for (int i = l; i <= r; ++i)
            if (max(a[i], x[r - l + 1]) != b[i])
                return false;
        return true;
    }

    bool chmin(int l, int r)
    {
        for (int i = l; i <= r; ++i)
            if (min(a[i], y[r - l + 1]) != b[i])
                return false;
        return true;
    }

    enum Op {none, cmax, cmin, down};

    V<V<Op>> f;
    V<V<int>> split;
    void dp(void)
    {
        f.assign(N, V<Op>(N, none));
        split.assign(N, V<int>(N));
        for (int len = 1; len <= n; ++len)
        {
            for (int l = 1; l + len - 1 <= n; ++l)
            {
                int r = l + len - 1;
                if (chmax(l, r))
                {
                    f[l][r] = cmax;
                    continue;
                }
                if (chmin(l, r))
                {
                    f[l][r] = cmin;
                    continue;
                }
                // [l, k] [k + 1, r]
                for (int k = l; k < r; ++k)
                {
                    if (f[l][k] != none && f[k][r] != none)
                    {
                        f[l][r] = down;
                        split[l][r] = k;
                        break;
                    }
                }
            }
        }
    }

    V<P<Op, P<int, int>>> ans;
    void dfs(int l, int r)
    {
        // ???
        if (f[l][r] == none)
            return;

        if (f[l][r] == cmax)
            return ans.push_back({cmax, {l, r}});
        if (f[l][r] == cmin)
            return ans.push_back({cmin, {l, r}});

        dfs(l, split[l][r]);
        dfs(split[l][r] + 1, r);
    }

    void print(void)
    {
        cout << ans.size() << '\n';
        for (auto [op, re] : ans)
        {
            auto [l, r] = re;
            cout << (op == cmax ? "chmax" : "chmin");
            cout << ' ' << l << ' ' << r << '\n';
        }
    }
    
    void solve()
    {
        cin >> n;
        N = n + 1;
        x.assign(N, 0);
        y.assign(N, 0);
        a.assign(N, 0);
        b.assign(N, 0);
        for (int i = 1; i <= n; ++i)
            cin >> x[i];
        for (int i = 1; i <= n; ++i)
            cin >> y[i];
        for (int i = 1; i <= n; ++i)
            cin >> a[i];
        for (int i = 1; i <= n; ++i)
            cin >> b[i];
        
        dp();
        if (f[1][n] == none)
        {
            cout << -1 << '\n';
            return;
        }
        dfs(1, n);
        print();
    };
} s;

int main(void)
{
    int T;
    cin >> T;
    while (T--)
        s.solve();
}