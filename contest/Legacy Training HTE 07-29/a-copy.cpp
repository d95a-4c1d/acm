#include <cstdio>
#include <cmath>

const int MAXN = 1e5;
int pri[MAXN], vis[MAXN], cnt;
void genpri(void)
{
    int limit = 100;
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
    int T;
    scanf("%d", &T);
    genpri();
    //for(int i = 1; i <= 20; i++) printf("%d\n", pri[i]);
    while(T--)
    {
        int n;
        scanf("%d", &n);
        for(int i = 1; i <= cnt; i++)
        {
            if((n - 1 - pri[i]) % pri[i] > 0)
            {
                printf("%d %d %d %d\n", n, pri[i], n - 1 - pri[i], 1);
                break;
            }
        }
    }
    return 0;
}