#include <iostream>
#include <vector>
#include <cassert>
using namespace std;

struct modint
{
    int x;

    modint operator+= (const modint rhs)
    {
        return modint{x = (x + rhs.x) % 10};
    }
};

int main(void)
{
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);

    int n, m;
    cin >> n >> m;

    vector<int> w(n + 1);
    vector<modint> f(m + 1), g(m + 1);
    f[0].x = 1;

    for (int i = 1; i <= n; ++i)
    {
        cin >> w[i];
        
        for (int j = m; j >= w[i]; --j)
        {
            g[j] += f[j];
            f[j] += f[j - w[i]];
            g[j] += g[j - w[i]];
        }
    }
}