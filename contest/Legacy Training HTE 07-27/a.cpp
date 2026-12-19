#include <cstdio>
const int MAXN = 5e5 + 114;
int ans[MAXN], n;
bool solve(int k, int i)
{
    if(i == n + 1) return k == 0 ? true : false;
    for(int j = ans[i-1]; j <= 16; j++)
    {
        ans[i] = j;
        if(solve(k^j, i+1)) return true;
    }
    return false;
}

int main(void)
{
    int T; scanf("%d", &T);
    while(T--)
    {
        int k; scanf("%d%d", &n, &k);
        if(n > 10)
        {
            if(n % 2 == 1)
            {
                for(int i = 1; i <= n-1; i++) printf("%d ", 1);
                printf("%d\n", 2);
            }
            else
            {
                for(int i = 1; i <= n-3; i++) printf("%d ", 1);
                printf("%d%d%d\n", 2, 2, 2);
            }
        }
        ans[0] = 1;
        solve(k, 1);
        for(int i = 1; i <= n; i++) printf("%d ", ans[i]);
        printf("\n");
    }
    return 0;
}