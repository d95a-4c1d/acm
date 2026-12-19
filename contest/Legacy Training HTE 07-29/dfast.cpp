#include <cstdio>
#include <cstring>

int n;
int limit;
int d[2000][2000];

int min(int a, int b){ return a < b ? a : b;}

void dfs1(int i, int a, int b)
{
    if(i > 15) return;
    if(a > 0 && b > 0) d[a][b] = min(d[a][b], i);
    if(a > b) dfs1(i + 1, a, a);
    dfs1(i + 1, a + b, b);
    dfs1(i + 1, a - 1, b);
}

int ans = 0x3f3f3f3f;

void dfs2(int i, int a, int b)
{
    if(i > 16) return;
    if(a < 2000 && b < 2000 && d[a][b] != 0x3f3f3f3f) return ans = min(ans, d[a][b] + i), void();
    if(a < b) dfs2(i + 1, a, a);
    dfs2(i + 1, a - b, b);
    dfs2(i + 1, a + 1, b);
}

int main(void)
{
    scanf("%d", &n);
    memset(d, 0x3f, sizeof d);
    dfs1(0, 1, 0);
    for(int i = n; i >= 1; i--)
    {
        dfs2(0, n, i);
    }
    printf("%d", ans);
    return 0;
}