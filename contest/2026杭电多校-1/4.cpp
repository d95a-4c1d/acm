#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
#define int long long

const int MAXN = 2e5 + 5;
int a[MAXN], b[MAXN], ga[MAXN], gb[MAXN];
vector<int> son[MAXN];

struct Solution
{
    int n, ans;
    void dfs(int u)
    {
        for (int v : son[u])
        {
            dfs(v);
            ga[u] += ga[v];
            gb[u] += gb[v];
        }

        auto cmp = [](int i, int j) {
            return gb[i] * ga[j] < ga[i] * gb[j];
        };

        sort(son[u].begin(), son[u].end(), cmp);

        int currb = 0;
        for (int i = 0; i < son[u].size(); ++i)
        {
            ans += currb * ga[son[u][i]];
            currb += gb[son[u][i]];
        }
    }

    void solve(void)
    {
        for (int i = 0; i <= n; ++i)
        {
            son[i].clear();
        }
        for (int i = 1; i <= n; ++i)
        {
            cin >> a[i];
            ga[i] = a[i];
        }
        for (int i = 1; i <= n; ++i)
        {
            cin >> b[i];
            gb[i] = b[i];
        }
        for (int i = 1; i <= n; ++i)
        {
            int f;
            cin >> f;
            son[f].push_back(i);
        }

        dfs(0);
    }

    Solution(int n) : n(n), ans(0) {}
};

signed main(void)
{    
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    int T;
    cin >> T;
    while (T--)
    {
        int n;
        cin >> n;
        Solution s(n);
        s.solve();
        cout << s.ans << '\n';
    }
}
// #include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
#define int long long

const int MAXN = 2e5 + 5;
int a[MAXN], b[MAXN], ga[MAXN], gb[MAXN];
vector<int> son[MAXN];

struct Solution
{
    int n, ans;
    void dfs(int u)
    {
        for (int v : son[u])
        {
            dfs(v);
            ga[u] += ga[v];
            gb[u] += gb[v];
        }

        auto cmp = [](int i, int j) {
            return gb[i] * ga[j] < ga[i] * gb[j];
        };

        sort(son[u].begin(), son[u].end(), cmp);

        int currb = 0;
        for (int i = 0; i < son[u].size(); ++i)
        {
            ans += currb * ga[son[u][i]];
            currb += gb[son[u][i]];
        }
    }

    void solve(void)
    {
        for (int i = 0; i <= n; ++i)
        {
            son[i].clear();
        }
        for (int i = 1; i <= n; ++i)
        {
            cin >> a[i];
            ga[i] = a[i];
        }
        for (int i = 1; i <= n; ++i)
        {
            cin >> b[i];
            gb[i] = b[i];
        }
        for (int i = 1; i <= n; ++i)
        {
            int f;
            cin >> f;
            son[f].push_back(i);
        }

        dfs(0);
    }

    Solution(int n) : n(n), ans(0) {}
};

signed main(void)
{    
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    int T;
    cin >> T;
    while (T--)
    {
        int n;
        cin >> n;
        Solution s(n);
        s.solve();
        cout << s.ans << '\n';
    }
}