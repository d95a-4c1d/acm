#include <iostream>
#include <vector>
#include <map>
#include <algorithm>
using namespace std;
#define int long long

struct re
{
    int val = 0, ext = 0;

    void append(re rhs)
    {
        if (val + ext + rhs.val >= val)
        {
            val = val + ext + rhs.val;
            ext = rhs.ext;
        }
        else
        {
            ext = ext + rhs.val + rhs.ext;
        }
    }

    void merge(re rhs)
    {
        val += rhs.val;
        ext = max(ext, rhs.ext);
    }
};

struct node
{
    re lazy{0, 0};
    map<int, re> mp;

    void merge(node &rhs)
    {
        rhs.push();

        for (auto [k, v] : rhs.mp)
            mp[k].merge(v);

        rhs.mp.clear();
        rhs.lazy = re{0, 0};
    }

    void push()
    {
        for (auto &[k, v] : mp)
            v.append(lazy);

        lazy = re{0, 0};
    }

    void swap(node &&rhs)
    {
        ::swap(lazy, rhs.lazy);
        ::swap(mp, rhs.mp);
    }
};

class Solution
{
    int n, q;

    vector<int> qsize, heavy;
    vector<node> init;
    vector<vector<int>> e;

    vector<int> ans;

    void input()
    {
        for (int i = 1; i <= n; ++i)
        {
            int a;
            cin >> a;
            init[i].lazy = re{a, 0};
        }

        for (int i = 1; i < n; ++i)
        {
            int u, v;
            cin >> u >> v;
            e[u].push_back(v);
            e[v].push_back(u);
        }

        for (int qid = 1; qid <= q; ++qid)
        {
            int k;
            cin >> k;

            for (int j = 1; j <= k; ++j)
            {
                int v;
                cin >> v;

                ++qsize[v];
                init[v].mp[qid] = re{0, 0};
            }
        }
    }

    void dfs_size(int u, int p)
    {
        for (int v : e[u])
        {
            if (v == p)
                continue;

            dfs_size(v, u);

            qsize[u] += qsize[v];

            if (heavy[u] == 0 || qsize[v] > qsize[heavy[u]])
                heavy[u] = v;
        }
    }

    void dfs(int u, int p)
    {
        if (heavy[u] == 0)
            return;

        dfs(heavy[u], u);
        swap(init[heavy[u]], init[u]);

        for (int v : e[u])
        {
            if (v != heavy[u] && v != p)
            {
                dfs(v, u);
                init[u].merge(init[v]);
            }
        }

        ;
    }

public:

    Solution(int n, int q)
        : n(n),
          q(q),
          qsize(n + 1),
          heavy(n + 1),
          init(n + 1),
          e(n + 1),
          ans(q + 1)
    {
    }

    void slv()
    {
        input();

        dfs_size(1, 0);
        dfs(1, 0);

        init[1].push();

        for (auto [qid, r] : init[1].mp)
            ans[qid] = r.val;

        for (int i = 1; i <= q; ++i)
            cout << ans[i] << '\n';
    }
};

signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--)
    {
        int n, q;
        cin >> n >> q;

        Solution sol(n, q);
        sol.slv();
    }

    return 0;
}