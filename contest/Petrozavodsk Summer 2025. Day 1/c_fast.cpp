#include <iostream>
#include <tuple>
#include <map>
#include <algorithm>
using namespace std;

const int LIM = 1e8 + 5;
const int INF = 0x3f3f3f3f;

bool vis[LIM];
int g[LIM], pri[LIM], cnt;
void euler(int c)
{
    for (int i = 2; i <= c; ++i)
    {
        if (!g[i])
            g[i] = i, pri[cnt++] = i;
        for (int j = 0; j < cnt; ++j)
        {
            int p = pri[j];
            if (i * p > c)
                break;
            g[i * p] = p;
            if (i % p == 0)
                break;
        }
    }
};

map<tuple<int, int, int>, int> cache;
int best = INF;

int dfs(int pre, int a, int b, int c, bool &exact)
{
    if (a + b + c == 0)
    {
        exact = true;
        return 0;
    }

    auto u = make_tuple(a, b, c);
    auto it = cache.find(u);
    if (it != cache.end())
    {
        exact = true;
        return it->second;
    }

    if (pre >= best)
    {
        exact = false;
        return INF;
    }

    int res = INF;
    bool allExact = true;
    for (int j = 0; j < cnt; ++j)
    {
        int p = pri[j];
        int cur = a % p + b % p + c % p;
        bool childExact;
        int sub = dfs(pre + cur, a / p, b / p, c / p, childExact);
        if (!childExact)
            allExact = false;
        if (sub < INF)
            res = min(res, cur + sub);
        if (p > max(max(a, b), c))
            break;
    }

    if (res < INF)
        best = min(best, pre + res);
    if (allExact)
        cache[u] = res;
    exact = allExact;
    return res;
}

int main(void)
{
    int a, b, c;
    cin >> a >> b >> c;
    euler(max(2, max(max(a, b), c)));
    bool exact = false;
    dfs(0, a, b, c, exact);
    cout << best << '\n';
}
