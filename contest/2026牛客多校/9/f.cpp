#include <iostream>
#include <vector>
#include <queue>
#include <optional>
using namespace std;

const int MAXN = 5e5 + 5;
int n, p[MAXN], fa[MAXN];
long long ans;
re val[MAXN];
queue<int> todo;

struct re
{
    int l, r, b, t;
    int len(void) {return r - l + 1;}
};

optional<pair<re, long long>> merge(re a, re b)
{
    if (a.t + 1 < b.b || b.t + 1 < a.b)
        return nullopt;
    return make_pair(re{
        min(a.l, b.l), max(a.r, b.r),
        min(a.b, b.b), max(a.t, b.t)},
        2ll * a.len() * b.len());
}

int root(int x)
{
    return fa[x] = fa[x] == x ? x : root(fa[x]);
}

void try_expand(int i)
{
    re reg = val[root(i)];
    auto [l, r, b, t] = reg;
    if (i <= 1 || i >= n || (l < i && i < r))
        return;
    if (i == l)
    {
        re lreg =  val[root(i - 1)];
        auto res = merge(reg, lreg);
        if (res)
        {
            ;
        }
    }
}

int main(void)
{
    cin >> n;
}