#include <iostream>
#include <vector>
#define int long long
using namespace std;

const int P = 998244353;

struct Graph
{
    int n;
    const vector<vector<int>> &e;

    Graph(int n, const vector<vector<int>> &e) : n(n), e(e) {}
};

struct CircleTree : Graph
{
    int found;
    vector<int> stk;
    vector<bool> vis;

    void dfs(int u, int p)
    {
        stk.push_back(u);
        vis[u] = true;
        bool vp = false;
        for (int v : e[u])
        {
            if (v == p && !vp)
            {
                vp = true;
                continue;
            }

            if (!vis[v])
            {
                dfs(v, u);
                continue;
            }
            
            if (found)
                continue;
            
            // found
            found = 1;
            for (int i = stk.size() - 1; i >= 0 && stk[i] != v; --i)
                ++found;
        }
        stk.pop_back();
    }

    int find(int root)
    {
        if (vis[root])
            return 0;
        found = 0;
        stk.clear();
        dfs(root, root);
        return found;
    }

    CircleTree(int n, const vector<vector<int>> &e) : Graph(n, e), found(false), vis(n + 1)
    {
        stk.reserve(n);
    }
};

int qpow(int x, int k)
{
    int res = 1;
    while (k)
    {
        if (k & 1)
            res = res * x % P;
        x = x * x % P;
        k >>= 1;
    }
    return res;
}

int inv2;

signed main(void)
{
    if (!0)
    {
        ios::sync_with_stdio(0);
        cin.tie(0), cout.tie(0);
    }
    int T;
    cin >> T;
    inv2 = qpow(2, P - 2);
    while (T--)
    {
        int n;
        cin >> n;
        vector<vector<int>> e(n + 1);
        for (int i = 1; i <= n; ++i)
        {
            int a, b;
            cin >> a >> b;
            e[a].push_back(b);
            e[b].push_back(a);
        }

        int sum = 0;
        CircleTree ct(n, e);
        for (int i = 1; i <= n; ++i)
        {
            sum += ct.find(i);
        }
        if (0)
        {
            printf("n: %lld, sum: %lld\n", n, sum);
        }
        int ans = (n + P - sum * inv2 % P) % P;
        cout << ans << '\n';
    }
}