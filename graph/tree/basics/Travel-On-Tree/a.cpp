#include <cassert>
#include <cstdio>
#include <cmath>
#include <vector>
#include <utility>
#include <algorithm>
using namespace std;

const int INF = 0x3f3f3f3f;

typedef vector<vector<int>> eet;

// To jump fastly
struct Ancestors
{
    const eet &e;

    vector<vector<int>> anc;

    void dfs(int u, int p)
    {
        anc[u][0] = p;
        for (int v : e[u])
            if (v != p)
                dfs(v, u);
    }

    int jump(int u, int d, int k = 0)
    {
        return d ? jump(d & 1 ? anc[u][k] : u, d >> 1, k + 1) : u;
    }
    
    Ancestors(const eet &e)
    : e(e)
    , anc(e.size() + 1, vector<int>((int)log2(e.size()) + 1))
    {
        dfs(1, 1);

        for (int k = 1; k < (int)log2(e.size()) + 1; ++k)
            for (int i = 1; i <(int) e.size(); ++i)
                anc[i][k] = anc[anc[i][k - 1]][k - 1];
    }
};

// To dive fastly
struct TreeChain
{
    const eet &e;

    vector<int> chain_idx;
    vector<int> offset;
    vector<vector<int>> chains;

    // Assign chain_idx and offset to node u.
    void dfs(int u, int p, int p_chain_idx, int p_offset)
    {
        chain_idx[u] = p_chain_idx;
        offset[u] = p_offset;
        chains[p_chain_idx].push_back(u);
    
        if (u != 1 && e[u].size() == 1)
            return;

        int x = INF;
        for (int v : e[u])
            if (v != p && v < x)
                x = v;
        
        dfs(x, u, p_chain_idx, p_offset + 1);

        for (int v : e[u])
            if (v != p && v != x)
            {
                chains.push_back(vector<int>());
                dfs(v, u, chains.size() - 1, 0);
            }
    }

    int dive(int u, int d)
    {
        if (offset[u] + d >= (int)chains[chain_idx[u]].size())
            return chains[chain_idx[u]].back();
        return chains[chain_idx[u]][offset[u] + d];
    }

    TreeChain(const eet &e)
    : e(e)
    , chain_idx(e.size() + 1)
    , offset(e.size() + 1)
    {
        chains.push_back(vector<int>());
        dfs(1, 1, chains.size() - 1, 0);
    }
};

// To move fastly
struct Solution
{
    const eet &e;

    Ancestors anc;
    TreeChain tcp;

    int move(int u, int d)
    {
        return d > 0 ? anc.jump(u, d) : tcp.dive(u, -d);
    }

    int travel(int s, const vector<int> &a)
    {
        for (int ai : a)
            s = move(s, ai);
        
        return s;
    }

    Solution(const eet &e)
    : e(e)
    , anc(e)
    , tcp(e)
    {}
};

// IO.
int main(void)
{
    int n, q;
    scanf("%d%d", &n, &q);

    eet e(n + 1);
    for (int i = 2, p; i <= n; ++i)
    {
        scanf("%d", &p);
        e[i].push_back(p);
        e[p].push_back(i);
    }

    Solution sol(e);
    while (q--)
    {
        int s, k;
        scanf("%d%d", &s, &k);

        vector<int> a(k);
        for (int &ai : a)
            scanf("%d", &ai);
        
        printf("%d\n", sol.travel(s, a));
    }

    return 0;
}