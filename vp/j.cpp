#include <map>
#include <set>
#include <string>
#include <algorithm>
#include <vector>
#include <iostream>
using namespace std;
#define int long long

using ll = long long;

const int MAXN = 1e6 + 5;
const string target = "SCCPC";
const set<string> S = {"CPC", "CCPC", "CCS", "CS", "C", "S", "PC", "PCCS", ""};

class Solution
{
    int n;
    const vector<vector<int>> &e;
    const string &str;

    vector<int[4]> pre, suf;
    ll ans;

    void dfs(int u, int p)
    {
        int tpre[4] = {0, 0, 0, 0}, tsuf[4] = {0, 0, 0, 0};
        for (int v : e[u]) if (v != p)
        {
            dfs(v, u);
            for (int i = 1; i < 4; ++i)
            {
                if (str[u] == target[i])
                    pre[u][i] += pre[v][i - 1];
                if (str[u] == target[4 - i])
                    suf[u][i] += suf[v][i - 1];
            }
            for (int i = 0; i < 4; ++i)
                tpre[i] += pre[v][i],
                tsuf[i] += suf[v][i];
        }

        if (str[u] == target[0])
            pre[u][0] += 1, ans += tsuf[3];
        if (str[u] == target[4])
            suf[u][0] += 1, ans += tpre[3];

        for (int i = 1; i < 4; ++i)
            if (str[u] == target[i])
                for (int v : e[u]) if (v != p)
                    ans += pre[v][i - 1] * (tsuf[3 - i] - suf[v][3 - i]);
    }

public:
    int answer(void) {return ans;}

    Solution(int n, const vector<vector<int>> &e, const string &str)
    : n(n), e(e), str(str)
    , pre(n + 1), suf(n + 1), ans(0)
    {
        dfs(1, 1);
    }
};

signed main(void)
{
    cin.tie(0)->sync_with_stdio(0);
    int T;
    cin >> T;
    while (T--)
    {
        int n;
        cin >> n;
        string s;
        cin >> s;
        string str = '\0' + s;
        vector<vector<int>> e(n + 1);
        for (int i = 0, u, v; i < n - 1; ++i)
            cin >> u >> v, e[u].push_back(v), e[v].push_back(u);
        Solution sol(n, e, str);
        cout << sol.answer() << '\n';
    }
}