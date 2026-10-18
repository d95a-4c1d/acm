#include <iostream>
using namespace std;

const int LIM = 1e8 + 5;
const int INF = 0x3f3f3f3f;

bool vis[LIM];
int pri[LIM], cnt;
void euler(int c)
{
    for (int i = 2; i <= c; ++i)
    {
        if (!vis[i])
            pri[cnt++] = i;
        for (int j = 0; j < cnt; ++j)
        {
            int p = pri[j];
            if (i * p > c)
                break;
            vis[i * p] = true;
            if (i % p == 0)
                break;
        }
    }
};

int best;
void dfs(int pre, int a, int b, int c)
{
    if (pre > best)
        return;
    if (a + b + c == 0)
    {
        best = min(best, pre);
        return;
    }
    for (int j = 0; j < cnt; ++j)
    {
        int p = pri[j];
        int cur = a % p + b % p + c % p;
        dfs(pre + cur, a / p, b / p, c / p);
        if (p > max(max(a, b), c))
            break;
    }
}

int main(void)
{
    int a, b, c;
    cin >> a >> b >> c;
    euler(c);
    best = INF;
    dfs(0, a, b, c);
    cout << best << '\n';
}