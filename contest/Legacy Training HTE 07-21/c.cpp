#include <cstdio>
const int MAXN = 1e5;
int stk1[MAXN], cnt1;
int stk2[MAXN], cnt2;

int main(void)
{
    int n, na, nb;
    scanf("%d%d%d", &n, &na, &nb);
    for(int i = 1; i <= na; i++)
    {
        int ka; scanf("%d", &ka);
        for(int j = 1; j <= ka; j++)
        {
            int a; scanf("%d",&a);
            stk1[cnt1++] = a;
        }
    }
    for(int i = 1; i <= nb; i++)
    {
        int kb; scanf("%d", &kb);
        for(int j = 1; j <= kb; j++)
        {
            int b; scanf("%d",&b);
            stk2[cnt2++] = b;
        }
    }
    int ans = 0;
    for(int i = 1; i <= n; i++)
    {
        int istk = 2;
        for(int j = cnt1 - 1; j; j--)
        {
            if(stk1[j] == i)
            {
                istk = 1;
                ans += cnt1 - 2 - j;
                for(int k = cnt1 - 1; k > j; k--)
                {
                    stk2[cnt2++] = stk1[k];
                }
            }
        }

        if(istk == 2)
        {
            for(int j = cnt2 - 1; j; j--)
            {
                if(stk2[j] == i)
                {
                    ans += cnt2 - 1 - j;
                    for(int k = cnt2 - 1; k >= j; k--)
                    {
                        stk1[cnt1++] = stk2[k];
                    }
                }
            }
        }
    }
    printf("%d\n", ans);
    return 0;
}