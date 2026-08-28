#include <iostream>
#include <vector>
#include <cstring>
#include <algorithm>
using namespace std;

const int MAX3N = 3 * 8 + 5;
int n;
long long curr, best;
int a[MAX3N][MAX3N];
bool vis[MAX3N];

void dfs(int dep)
{
    if (dep == 0)
    {
        curr = 0;
        memset(vis, 0, sizeof(vis));
        dfs(1);
        return;
    }

    if (dep == n + 1)
    {
        best = max(best, curr);
        return;
    }

    for (int i = 1; i <= 3 * n; ++i)
    {
        for (int j = 1; j <= 3 * n; ++j)
        {
            for (int k = 1; k <= 3 * n; ++k)
            {
                if (!vis[i] && !vis[j] && !vis[k])
                {
                    vis[i] = vis[j] = vis[k] = 1;
                    int delta = a[i][j] + a[i][k] + a[j][k];
                    curr += delta;
                    dfs(dep + 1);
                    vis[i] = vis[j] = vis[k] = 0;
                }
            }
        }
    }
}

int main(void)
{
    ;
}