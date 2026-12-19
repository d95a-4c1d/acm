#include <stdio.h>

int main(void)
{
    int n, next[101] = {0}, vis[101] = {0}, has[101] = {0};
    scanf("%d", &n);
    for (int i = 0; i < n; ++i)
    {
        int a, b;
        scanf("%d%d", &a, &b);
        next[a] = b;
        vis[b] = 1;
        has[a] = 1;
    }
    int cur = 1;
    while (cur <= 100 && (!has[cur] || vis[cur]))
        ++cur;
    for (int i = 0; i < n; ++i)
    {
        printf("%d%c", cur, i == n - 1 ? '\n' : ' ');
        cur = next[cur];
    }
    return 0;
}
