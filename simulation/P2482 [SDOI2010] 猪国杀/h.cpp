#include <bits/stdc++.h>
using namespace std;
int main(void)
{
    int js = 0, n;
    cin >> n;
    for(int i=1;i<=n;i++)
    {
        int a;
        cin >> a;
        int ans=a%10;
        a/=10;
//        cout<<ans<<" "<<a[i];
//        return 0;

        for(int j=1;j<=3;j++)
        {
            ans-=a%10;// 李梓诚 刁浩城 甘皓天 李梵语 下课
            a/=10;
        }
        if(ans>0)
        {
            js++;
        }
    }
    cout << js;
}