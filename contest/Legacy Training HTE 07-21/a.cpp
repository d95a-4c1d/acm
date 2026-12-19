#include <cstdio>
#define int long long
const int MAXN = 1e7 +114;
int vis[MAXN], pri[MAXN], cnt;
void genpri(void)
{
    for(int i = 2; i < MAXN; i++)
    {
        if(!vis[i]) pri[++cnt] = i;
        for(int j = 1; j <= cnt && i * pri[j] < MAXN; j++)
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
signed main(void)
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
    
    if(gcd(a[1], a[2]) == gcd(a[2], a[3]) && gcd(a[2], a[3]) == gcd(a[3], a[4]))
    {
        int p = gcd(a[1], a[2]);
        for(int i = 5; i <= n; i++) 
            if(vis[a[i] / p] || a[i] % p != 0) return printf("%d\n", a[i]), 0;
    }
    else
    {
        if(gcd(a[1], a[2]) == gcd(a[2], a[3])) return printf("%d\n", a[4]), 0;
        if(gcd(a[2], a[3]) == gcd(a[3], a[4])) return printf("%d\n", a[1]), 0;
        if(gcd(a[3], a[4]) == gcd(a[4], a[1])) return printf("%d\n", a[2]), 0;
        if(gcd(a[4], a[1]) == gcd(a[1], a[2])) return printf("%d\n", a[3]), 0;
    }
    return 0;
}