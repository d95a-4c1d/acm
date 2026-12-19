#include <iostream>
#include <vector>
#include <array>
#include <algorithm>
using namespace std;

using vi = vector<int>;
using vvi = vector<vi>;

struct Calculator
{
    const vvi &e;
    int root;
    vector<array<long long, 4>> bac;

    void dfs(int u, int p, int d, int t)
    {
        bac[d][t] += bac[d][t - 1];
        for (int v : e[u])
            if (v != p)
                dfs(v, u, d + 1, t);
    }

    long long calc(void)
    {
        long long ans = 0;
        for (int i = 0; i < e.size(); ++i)
            bac[i][0] = 1;
        for (int v : e[root])
            for (int t = 3; t > 0; --t)
                dfs(v, root, 1, t);
        for (int d = 0; d < bac.size(); ++d)
            ans += bac[d][3];
        return ans;
    }

    Calculator(const vvi &e, int root) : e(e), root(root), bac(e.size()) {}
};

int main()
{
    int n;
        cin >> n;
        vvi e(n + 1);
    for (int i = 1; i <= n - 1; ++i)
    {
        int u, v;
        cin >> u >> v;
        e[u].push_back(v);
        e[v].push_back(u);
    }
    
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
        ans += Calculator(e, i).calc();
    cout << ans << endl;
}