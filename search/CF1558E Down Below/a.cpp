#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

class Judgement
{
    int n, m, curr;
    long long sum;
    const vector<vector<int>> &e;
    vector<int> a, prev;
    const vector<int> &b;
    vector<bool> vis;
    
    bool found;
    void dfs(int u, int p)
    {
        if (vis[u])
        {
            while (prev[u])
                curr += a[u], a[u] = 0, u = prev[u];
            while (prev[p])
                curr += a[p], a[p] = 0, p = prev[p];
            return found = true, void();
        }
        vis[u] = 1;
        for (int v : e[u])
            if (v != p && curr >= b[v])
                prev[v] = u, dfs(v, u);
    }

    bool run(void)
    {
        do
        {
            found = false;
            vis.assign({false});
            for ()
        } while (found);
        

    }

    Judgement(int x, int n, int m, const vector<int> &a, const vector<int> &b, const vector<vector<int>> &e)
        : n(n), m(m), curr(x), e(e), a(a), prev(n + 1), b(b), vis(n + 1) { }
};


int main(void)
{
}