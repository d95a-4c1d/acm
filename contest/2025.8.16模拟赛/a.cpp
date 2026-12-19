#include <cstdio>
#include <climits>
#include <vector>
#include <utility>
#include <algorithm>
using namespace std;

const int INF = 0x3f3f3f3f;

int main(void)
{
    int n, m;
    scanf("%d%d", &n, &m);

    vector<int> x(n + m + 2), a(m + 1);
    x[0] = INT_MIN, x[n + m + 1] = INT_MAX;
    for (int i = 1; i <= n + m; ++i)
        scanf("%d", &x[i]);

    for (int i = 1, cnt = 0, prev = 0; i <= n + m + 1; ++i)
    {
        int t;
        if (i < n + m + 1)
            scanf("%d", &t);
        if (t || i == n + m + 1)
        {
            for (int j = prev + 1; j < i; ++j)
                ++(x[j] - x[prev] <= x[i] - x[j] ? a[cnt] : a[cnt + 1]);
            ++cnt, prev = i;
        }
    }

    for (int i = 1; i <= m; ++i)
        printf("%d ", a[i]);
    return 0;
}