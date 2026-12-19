#include <cassert>
#include <iostream>
#include <cstring>
#include <vector>
using namespace std;
const int MAXN = 1e3 + 5;

vector<int> son[MAXN], ans;
int n, fa[MAXN];

void clear(void)
{
    for (int i = 1; i <= n; ++i)
    {
        son[i].clear();
        fa[i] = 0;
    }
    ans.clear();
    n = 0;
}

void changefa_to_with(int u, int p, int v)
{
    for (int i = 1, ed = p - fa[u]; i <= ed; ++i)
    {
        ans.push_back(v);
    }
}

int main(void)
{
    int T;
    cin >> T;
    while (T--)
    {
        cin >> n;
        for (int i = 1; i <= n; ++i)
        {
            cin >> fa[i];
            son[fa[i]].push_back(i);
            if (fa[i] > i)
            {
                cout << "NO\n";
                goto end;
            }
        }
        for (int i = 1; i <= n; ++i)
        {
            changefa_to_with(fa[i], fa[i], i);
        }
        for (int i = 1; i <= n; ++i)
        {
            if (son[i].size() > 0)
            {
                changefa_to_with(i, son[i][0], son[i][0]);
                int prev = son[i][0], pprev = i;
                for (int j = 1; j < son[i].size(); ++j)
                {
                    changefa_to_with(prev, son[i][j], pprev);
                    pprev = prev, prev = son[i][j];
                }
            }
        }
        cout << "YES" << '\n' << ans.size() << '\n';
        for (int i = 1; i < ans.size(); ++i)
        {
            cout << ans[i] << ' ';
        }
        cout << '\n';
        end:
        clear();
    }
}