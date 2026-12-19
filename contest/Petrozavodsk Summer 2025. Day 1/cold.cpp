#include <iostream>
using namespace std;

const int LIM = 1e8 + 5;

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

int f(int x, int a, int b, int c, int cost)
{
    vis[x] = true;
    cost += a / x + b / x + c / x;
    a %= x, b %= x, c %= x;
    return x == 1 ? cost : f(x / g[x], a, b, c, cost);
}

int main(void)
{
    int a, b, c;
    cin >> a >> b >> c;
    euler(c);
    int ans = 0x3f3f3f3f;
    for (int i = c; i >= 1; --i)
    {
        if (vis[i])
            continue;
        ans = min(ans, f(i, a, b, c, 0));
    }
    cout << ans << '\n';
}