#include <cstdio>

const int MAXN = 1e6;

int pri[MAXN];
bool vis[MAXN];
char tb[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";

int main(void)
{
    int *top = pri;
    for(int i = 2; i < MAXN; ++i)
    {
        if(!vis[i]) *top++ = i;
        for(int *j = pri; j < top && *j * i < MAXN; ++j)
        {
            vis[i * *j] = true;
            if(i % *j == 0) break;
        }
    }

    int n;
    scanf("%d", &n);
    for(int i = 1; i <= n; ++i)
    {
        int m = i * i, curr = i - 1, cnt = 0;
        for(int j = 1; cnt < m; ++j)
        {
            if(vis[j + tb[curr]]) putchar(' ');
            else putchar(tb[curr]), curr = (curr + 1) % 26, ++cnt;
        }
        putchar('\n');
    }
    return 0;
}