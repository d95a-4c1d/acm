#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
const int MAXN = 1000 + 5;
int fa[MAXN];
vector<int> son[MAXN];

struct Solution
{
    int n;

    vector<int> ans;

    void change_fa_to_with(int u, int p, int v)
    {
        int div = p - fa[u];
        for (int i = 1; i <= div; ++i)
            ans.push_back(v);
    }

    void proc1(void)
    {
        for (int i = 1; i <= n; ++i)
        {
            if (son[i].size() > 0)
            {
                change_fa_to_with(i, i, son[i][0]);
            }
        }
    }

    void proc2(void)
    {
        for (int i = 1; i <= n; ++i)
        {
            if (son[i].size() > 0)
            {
                change_fa_to_with(i, son[i][0], son[i][0]);
                int pre = son[i][0], ppre = i;
                for (int j = 1; j < (int)son[i].size(); ++j)
                {
                    change_fa_to_with(pre, son[i][j], ppre);
                }
            }
        }
    }

    Solution(int n) : n(n)
    {
        for (int i = 1; i <= n; ++i)
        {
            cin >> fa[i];
            if (fa[i] > i)
            {
                cout << "NO\n";
                return;
            }
            son[fa[i]].push_back(i);
        }

        proc1();
        proc2();

        cout << "YES\n";
        cout << ans.size() << '\n';
        for (int i = 0; i < (int)ans.size(); ++i)
        {
            cout << ans[i] << ' ';
        }
        cout << '\n';
    }

    ~Solution()
    {
        for (int i = 1; i <= n; ++i)
            fa[i] = 0, son[i].clear();
    }
};

int main(void)
{
    int T;
    cin >> T;
    while (T--)
    {
        int n;
        cin >> n;
        Solution s(n);
    }
}