#include <cstdio>
#include <map>
#include <vector>
#include <array>
#include <stack>
#include <utility>
#include <numeric>
#include <algorithm>
#define int long long
#define fi first
#define se second
using namespace std;

const int N = 3e5 + 1;
const int MAXN = 3e5 + 5;

int version, sum;
array<int, 2 * MAXN> ans, fa, szx, szy;
stack<pair<int&, int>> stk;
struct re {int l, r, a, b;} q[MAXN];

int rt(int x)
{
    while (fa[x] != x) x = fa[x];
    return x;
};

int E(int p)
{
    return szx[p] * szy[p];
};

int &set(int &a)
{
    ++version;
    stk.push({a, a});
    return a;
}

void ln(int a, int b)
{
    b += N;
    a = rt(a), b = rt(b);
    if (a == b) return;
    if (szx[a] + szy[a] > szx[b] + szy[b]) swap(a, b);
    set(sum) -= E(a) + E(b);
    set(fa[a]) = b;
    set(szx[b]) += szx[a];
    set(szy[b]) += szy[a];
    set(sum) += E(b);
};

void ret(int ver)
{
    while (version != ver)
    {
        auto pr = stk.top();
        pr.fi = pr.se;
        stk.pop();
        --version;
    }
};

void solve(int l, int r, const vector<re> &q)
{
    int m = (l + r) / 2;
    int snapshot = version;
    vector<re> lq, rq;
    for (const re &i : q)
    {
        if (i.l <= l && r <= i.r) ln(i.a, i.b);
        else
        {
            if (i.l <= m) lq.push_back(i);
            if (i.r > m) rq.push_back(i);
        }
    }
    if (l < r) solve(l, m, lq), solve(m + 1, r, rq);
    else ans[l] = sum;
    ret(snapshot);
    if (l == r) ans[l + 1] = sum;
}

signed main(void)
{
    iota(fa.begin(), fa.end(), 0);
    fill_n(szx.begin() + 1, N, 1);
    fill_n(szy.begin() + N + 1, N, 1);
    int m;
    scanf("%lld", &m);
    re *p = q;
    map<pair<int, int>, int> st;
    for (int t = 1; t <= m; ++t)
    {
        int x, y;
        scanf("%lld%lld", &x, &y);
        int l, r = t - 1;
        if ((l = st[{x, y}])) *p++ = {l, r, x, y}, st[{x, y}] = 0;
        else st[{x, y}] = t;
    }
    for (auto pr : st) if (pr.se)
        *p++ = {pr.se, m + 1, pr.fi.fi, pr.fi.se};
    solve(1, m + 1, vector<re>(q, p));
    for (int i = 1; i <= m; ++i)
        printf("%lld ", ans[i]);
    return 0;
}