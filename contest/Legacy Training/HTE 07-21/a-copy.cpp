#include <cstdio>

const int MAXN = 1e7 +114;
int vis[MAXN], pri[MAXN], cntpri;
void genpri(void)
{
    for(int i = 2; i < MAXN; i++)
    {
        if(!vis[i]) pri[++cntpri] = i;
        for(int j = 1; j <= cntpri && i * pri[j] < MAXN; j++)
        {
            vis[pri[j] * i] = 1;
            if(i % pri[j] == 0) break;
        }
    }
}
void swp(int &a, int &b){int t = a; a = b; b = t;}
int gcd(int a, int b)
{
    if(a < b) swp(a, b);
    return b == 0 ? a : gcd(b, a % b);
}
int a[MAXN];
int main(void)
{
    int n; scanf("%d", &n);
    genpri();
    for(int i = 1; i <= n; i++)
    {
        scanf("%d", a+i);
        if(!vis[a[i]])
        {
            printf("%d\n", a[i]);
            return 0;
        }
    }
    for(int i = 4; i <= 10000; i++)
    {
        if(!vis[i]) continue;
        int cnt = 0, object = 0;
        for(int j = 1; j <= n; j++)
        {
            if(vis[a[j] / i])
            {
                cnt++;
                object = a[j];
            }
        }
        if(cnt == 1)
        {
            printf("%d\n", object);
            return 0;
        }
    }
    return 0;
}