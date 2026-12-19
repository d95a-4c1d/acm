#include <cassert>
#include <cstdio>
#include <cmath>
#include <vector>
#include <utility>
#include <algorithm>
using namespace std;

const int INF = 0x3f3f3f3f;

typedef vector<vector<int>> eet;

int main(void)
{
    int n, q;
    scanf("%d%d", &n, &q);
    
    eet e(n + 1);
    vector<int> fa(n + 1);
    fa[1] = 1;
    for (int i = 2, p; i <= n; ++i)
    {
        scanf("%d", &p);
        fa[i] = p;
        e[i].push_back(p);
        e[p].push_back(i);
    }

    while (q--)
    {
        int s, k;
        scanf("%d%d", &s, &k);

        for (int i = 0; i < k; ++i)
        {
            int ai;
            scanf("%d", &ai);
            if (ai > 0)
            {
                for (int j = 0; j < ai; ++j)
                    s = fa[s];
            }
            else
            {
                for (int j = 0; j < -ai; ++j)
                {
                    int min = INF;
                    if (s != 1 && e[s].size() == 1)
                        continue;
                    for (int v : e[s])
                        if (v < min && v != fa[s])
                            min = v;
                    s = min;
                }
            }
        }

        printf("%d\n", s);
    }

    return 0;
}