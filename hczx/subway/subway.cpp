#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Tarjan
{
    int n;
    const vector<vector<int>> &e;

    vector<int> sccid;

    vector<bool> vis;
    vector<int> stack;

    Tarjan(int n, const vector<vector<int>> &e)
    : n(n), e(e)
    , sccid(n + 1)
    , vis(n + 1)
    {
        stack.reserve(n);
    }

    void dfs(int u, int p)
    {
        stack.push_back(u);
        vis[u] = 1;
        for(int v : e[u])
        {
            if (v == p)
                continue;

            if (!vis[v])
            {
                dfs(v, u);
                continue;
            }

            
        }

        stack.pop_back();
    }

    vector<int> run(void)
    {
        for (int i = 1; i <= n; ++i)
            dfs(i, i);
        return sccid;
    }
};

int main(void)
{
    ;
}