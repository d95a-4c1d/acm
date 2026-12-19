#include <iostream>
#include <random>
using namespace std;

const int MAXN = 5e5 + 5;
long long w[MAXN], r[MAXN], sw[MAXN], sr, ok;

void destroy(int u, int v)
{
    sr -= w[u];
    r[v] -= w[u];
}
void destroy(int v)
{
    sr -= r[v];
    r[v] = 0;
}
void fix(int u, int v)
{
    sr += w[u];
    r[v] += w[u];
}
void fix(int v)
{
    sr += sw[v] - r[v];
    r[v] = sw[v];
}

int main(void)
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr), cout.tie(nullptr);
    mt19937 rd(114514);
    int n, m, q;
    cin >> n >> m;
    for(int i = 1; i <= n; ++i) w[i] = rd(), ok += w[i];
    while(m--)
    {
        int u, v;
        cin >> u >> v;
        fix(u, v), sw[v] = r[v];
    }
    cin >> q;
    while(q--)
    {
        int t, u, v;
        cin >> t;
        switch (t)
        {
        case 1:
            cin >> u >> v, destroy(u, v), cout << (sr == ok ? "YES" : "NO") << "\n";
            break;
        case 2:
            cin >> u, destroy(u), cout << (sr == ok ? "YES" : "NO") << "\n";
            break;
        case 3:
            cin >> u >> v, fix(u, v), cout << (sr == ok ? "YES" : "NO") << "\n";
            break;
        case 4:
            cin >> u, fix(u) , cout << (sr == ok ? "YES" : "NO") << "\n";
            break;
        }
    }
    return 0;
}