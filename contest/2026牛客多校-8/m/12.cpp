#include <iostream>
#include <vector>
#include <queue>
#include <utility>
#include <cstring>
using namespace std;

const int INF = 0x3f3f3f3f;

void fio(void)
{
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
}

using minpq = priority_queue<long long, vector<long long>, greater<long long>>;

struct alg
{
    using vvi = vector<vector<int>>;

    int n;
    const vvi &son;

    virtual long long run(void) = 0;

    alg(int n, const vvi &son) : n(n), son(son) {}
};


struct alg_hei : alg
{
    using alg::alg;

    long long dfs(int u)
    {
        if (son[u].size() == 0)
            return 0;

        minpq q;
        for (int v : son[u])
            q.push(dfs(v) + 1);

        while (q.size() > 2)
        {
            long long a = q.top();
            q.pop();
            long long b = q.top();
            q.pop();
            q.push(max(a, b) + 1);
        }

        long long res = q.top();
        q.pop();
        if (!q.empty())
            res = max(res, q.top());
        return res;
    }

    long long run(void) override
    {
        return dfs(1);
    }
};

struct alg_dep : alg
{
    using alg::alg;

    pair<long long, int> dfs(int u)
    {
        if (son[u].size() == 0)
            return make_pair(0, 1);

        minpq q;
        long long res = 0;
        int size = 1;
        for (int v : son[u])
        {
            auto [vres, vsize] = dfs(v);
            res += vres + vsize * 1;
            size += vsize;
            q.push(vsize);
        }

        while (q.size() > 2)
        {
            long long a = q.top();
            q.pop();
            long long b = q.top();
            q.pop();
            res += a + b;
            q.push(a + b);
        }

        return make_pair(res, size);
    }

    long long run(void) override
    {
        return dfs(1).first;
    }
};

void solve(void)
{
    int n;
    cin >> n;
    vector<vector<int>> son(n + 1);
    for (int i = 2; i <= n; ++i)
    {
        int p;
        cin >> p;
        son[p].push_back(i);
    }
    alg_hei h(n, son);
    alg_dep d(n, son);
    cout << h.run() << ' ' << d.run() << '\n';
}

int main(void)
{
    fio();
    int T;
    cin >> T;
    while (T--)
        solve();
}