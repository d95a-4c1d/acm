#include<bits/stdc++.h>
using namespace std;
const int N = 1e5 + 5;
int sum[N];
int n;
int a[N];
int b[N];
int ans[N];
int main()
{
    scanf("%d", &n);
    scanf("\n");
    for(int i = 1;i <= n;i++)
    {
        char s;
        scanf("%c", &s);
        a[i] = s - '0';
        if(a[i] == 1)
            sum[i] = sum[i - 1] + 1;
        else
            sum[i] = sum[i - 1] - 1;
    }
    scanf("\n");
    for(int i = 1;i <= n;i++)
    {
        char s;
        scanf("%c", &s);
        b[i] = s - '0';
        bool flag = true;
        for(int j = i;j <= n;j += 4)
        {
            int l1 = j - i + 1;
            int l2 = j - i + 2;
            int l3 = j - 1 + 3;
            int l4 = j - 1 + 4;
            int cnt1 = sum[j] - sum[l1 - 1];
            int cnt2 = sum[j + 1] - sum[l2 - 1];
            int cnt3 = sum[j + 2] - sum[l3 - 1];
            int cnt4 = sum[j + 3] - sum[l4 - 1];
            if((cnt1 <= 0 && j <= n) || (cnt2 <= 0 && j + 1 <= n) || (cnt3 <= 0 && j + 2 <= n) || (cnt4 <= 0 && j + 3 <= n))
            {
                if(b[i] == 1)
                {
                    ans[i] = 0;
                    flag = false;
                    break;
                }
            }
            if((cnt1 > 0 && j <= n) || (cnt2 > 0 && j + 1 <= n) || (cnt3 > 0 && j + 2 <= n) || (cnt4 > 0 && j + 3 <= n))
            {
                if(b[i] == 0)
                {
                    ans[i] == 0;
                    flag = false;
                    break;
                }
            }
        }
        if(flag)
            ans[i] = 1;
    }
    // for(int i = 1;i <= n;i++)
    //     printf("%d",a[i]);
    // printf("\n");
    // for(int i = 1;i <= n;i++)
    //     printf("%d",b[i]);
    // printf("\n");
    for(int i = 1;i <= n;i++)
        printf("%d",ans[i]);
    return 0;
}