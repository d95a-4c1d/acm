#include <cstdio>
#include <cctype>
#include <vector>
#include <stack>
#include <utility>
#include <functional>
using namespace std;

struct ust
{
    int version = 0;
    vector<int> fa, sz;
    stack<pair<int&, int>> stkfa, stksz;
    ust(int N) : fa(N + 1), sz(N + 1)
    {
        for (size_t i = 0; i < fa.size(); ++i)
            fa[i] = i, sz[i] = 1;
    }
    int rt(int x)
    {
        while (fa[x] != x) x = fa[x];
        return x;
    }
    void ln(int x, int y)
    {
        x = rt(x), y = rt(y);
        if (x == y) return;
        if (sz[x] > sz[y]) swap(x, y);
        stkfa.push({fa[x], fa[x]});
        stksz.push({sz[y], sz[y]});
        ++version, fa[x] = y, sz[y] += sz[x];
    }
    void ret(int ver)
    {
        while(version > ver)
        {
            stkfa.top().first = stkfa.top().second;
            stksz.top().first = stksz.top().second;
            stkfa.pop(), stksz.pop(), --version;
        }
    }
};

struct que
{
    int x, y, l, r;
};

vector<bool> solve(int n, int k, const vector<que> &v)
{
    int com = 0;
    ust u(2 * n);
    vector<bool> ans(k + 1);
    function<void(int, int, const vector<que>&)>
        f = [&](int l, int r, const vector<que> &v)
    {
        int m = (l + r) / 2, bak = com, shoot = u.version;
        vector<que> lq, rq;
        for (const que &q : v)
        {
            if (q.l <= l && q.r >= r)
            {
                u.ln(q.x, q.y + n), u.ln(q.x + n, q.y);
                if (u.rt(q.x) == u.rt(q.x + n)) ++com;
                if (u.rt(q.y) == u.rt(q.y + n)) ++com;
                continue;
            }
            if (q.l <= m) lq.push_back(q);
            if (q.r > m) rq.push_back(q);
        }
        if (l < r) f(l, m, lq), f(m + 1, r, rq);
        else ans[l] = com == 0;
        com = bak, u.ret(shoot);
    }; f(0, k, v);
    return vector<bool>(ans.begin() + 1, ans.end());
}

int main(void)
{
    int n, m, k;
    scanf("%d%d%d", &n, &m, &k);
    vector<que> v(m);
    for (que & q : v)
    {
        int x, y, l, r;
        scanf("%d%d%d%d", &x, &y, &l, &r);
        q = {x, y, l + 1, r};
    }
    for (bool i : solve(n, k, v)) puts(i ? "Yes" : "No");
    return 0;
}