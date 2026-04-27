#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

#define in
#define out

const int MAXN = 30000 + 5;

struct edge
{
    int v, w;
};

struct re
{
    int dis, rank;
};

struct mono
{
    vector<re> stk;

    mono merge(const mono &a, const mono &b)
    {
        mono c;
        auto l = a.stk.begin(), r = b.stk.begin();
        while (l != a.stk.end() && r != b.stk.end()) {
            if (l->dis < r->dis) {
                c.stk.push_back(*l);
                ++l;
            } else if (l->dis > r->dis) {
                c.stk.push_back(*r);
                ++r;
            } else {
                c.stk.push_back({l->dis, max(l->rank, r->rank)});
                ++l;
                ++r;
            }
        }
        while (l != a.stk.end()) {
            c.stk.push_back(*l);
            ++l;
        }
        while (r != b.stk.end()) {
            c.stk.push_back(*r);
            ++r;
        }
        return c;
    }
};

in int n, m;
in int r[MAXN];
in vector<edge> e[MAXN];

out int ans;

void IO(void)
{
    cin >> n >> m;
    for (int i = 1; i <= n; ++i) {
        cin >> r[i];
    }
    for (int i = 0; i < m; ++i) {
        int u, v, w;
        cin >> u >> v >> w;
        e[u].push_back({v, w});
        e[v].push_back({u, w});
    }
}