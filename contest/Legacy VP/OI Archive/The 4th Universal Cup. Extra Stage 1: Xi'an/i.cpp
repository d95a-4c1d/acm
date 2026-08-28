#include <iostream>
using namespace std;

const int MAXN = 3000 + 5;
int M[MAXN][MAXN], fa[MAXN];

int make_lca(int i, int j, int lca)
{
    if ()
}

int main(void)
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        for (int j = i; j <= n; ++j)
        {
            cin >> M[i][j];
            int lca = M[1][i] ^ M[1][j] ^ M[i][j];
            if (fa[i] != fa[j])
                fa[fa[i]] = fa[fa[j]] = lca;
            if (fa[i] != lca)
                fa[lca] = fa[i], fa[i] = lca, fa[j] = lca;
        }
    for (int i = 2; i <= n; ++i)
        cout << fa[i] << ' ' << i << '\n';
    return 0;
}