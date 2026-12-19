#include <cstdio>
#include <cmath>

const int MAXN = 1e5;

int t, n;

int pri[MAXN], vis[MAXN], cnt;
void genpri(void)
{
    int limit = 1e5;
    for(int i = 2; i <= limit; i++)
    {
        if(!vis[i]) pri[++cnt] = i;
        for(int j = 1; j <= cnt; j++)
        {
            if(i * pri[j] > limit) break;
            vis[i * pri[j]] = 1;
            if(i % pri[j] == 0) break;
        }
    }
}

int main(void)
{
    scanf("%d", &n);
    genpri();
    for(int i = 1; i <= n; i++) printf("%d\n", pri[i]);
    return 0;
}