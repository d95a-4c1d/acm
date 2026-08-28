#include <cstdio>
#include <algorithm>
#include <vector>
#include <set>
using namespace std;

const int MAXN = 5e4 + 5;
const int MAXM = 1e5 + 5;

int head[MAXN], nxt[MAXM], to[MAXM], dis[MAXM], cnt;
void addedge(int u, int v, int w)
{
    nxt[++cnt] = head[u];
    head[u] = cnt;
    to[cnt] = v;
    dis[cnt] = w;
}

int n, m, l, r;

int skadi(const auto begin, const auto end, int lim)
{
    int res = 0;
    auto p1 = begin,
         p2 = lower_bound(begin, end, lim - *p1);
    while(p2 == end && p1 != end)
        ++p1, p2 = lower_bound(begin, end, lim - *p1);
    auto p3 = p2;
    if(p2 != end && p1 != end)
    {
        ++p1, --p2, ++p3, ++res;
        while(p1 <= p2)
        {
            if(p1 < p2 && *p1 + *p2 >= lim) ++res, --p2;
            else if(p3 != end, *p1 + *p3 >= lim) ++res, ++p3;
            ++p1;
        }
        if(distance(p3, end) > 1) res += skadi(p3, end, lim);
    }
}

int lim, f[MAXN], g[MAXN];
void dfs(int u, int fa)
{
    f[u] = g[u] = 0;
    multiset<int> st;
    vector<int> vc;
    for(int i = head[u]; i; i = nxt[i])
    {
        int v = to[i], w = dis[i];
        if(v != fa)
        {
            dfs(v, u);
            f[u] += f[v];
            int tmp = g[v] + w;
            if(tmp >= lim) ++f[u];
            else vc.push_back(tmp);
        }
    }
    sort(vc.begin(), vc.end());
    if(!st.empty()) g[u] = *st.rbegin();
}

bool check(int x)
{
    lim = x;
    dfs(1, 1);
    return f[1] >= m;
}

int main(void)
{
    l = 0x3f3f3f3f, r = 0;
    scanf("%d%d", &n, &m);
    for(int i = 2; i <= n; i++)
    {
        int u, v, w;
        scanf("%d%d%d", &u, &v, &w);
        addedge(u, v, w), addedge(v, u, w);
        l = min(l, w), r += w;
    }
    r /= m;    
    while(l < r)
    {
        int m = (l + r + 1) / 2;
        check(m) ? l = m : r = m - 1;
    }
    return printf("%d", l), 0;
}