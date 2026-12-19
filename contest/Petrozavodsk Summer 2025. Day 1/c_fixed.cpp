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
int dfs(int a, int b, int c)
{
    if (a + b + c == 0)
        return 0;

    auto u = make_tuple(a, b, c);
    auto it = cache.find(u);
    if (it != cache.end())
        return it->second;

    int res = INF;
    for (int j = 0; j < cnt; ++j)
    {
        int p = pri[j];
        int cur = a % p + b % p + c % p;
        res = min(res, cur + dfs(a / p, b / p, c / p));
        if (p > max(max(a, b), c))
            break;
    }
    return cache[u] = res;
}

int main(void)
{
    int a, b, c;
    cin >> a >> b >> c;
    euler(max(2, max(max(a, b), c)));
    cout << dfs(a, b, c) << '\n';
}
