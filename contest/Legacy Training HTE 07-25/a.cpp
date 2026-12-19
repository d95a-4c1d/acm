#include <cstdio>
#include <algorithm>
const int MAXN = 1e5+114;
int val[MAXN];
int main(void)
{
    int n, m, pa = 0, pb = 0;
    scanf("%d%d", &n, &m);
    for(int i = 1; i <= n; i++) scanf("%d", &val[i]), val[i] *= 2;
    for(int i = 1; i <= m; i++) {
        int u, v, w;
        scanf("%d%d%d", &u, &v, &w), val[u] += w, val[v] += w;
    }
    std::sort(val+1, val+n+1, [](int a, int b){return a > b;});
    for(int i = 1; i <= n; i++)
        if(i & 1) pa += val[i];
        else pb += val[i];
    return printf("%d", (pa - pb) / 2), 0;
}