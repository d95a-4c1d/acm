#include<bits/stdc++.h>
#define int long long
using namespace std;
int n;
int a[2005][2005];
set<int> d[2005],ling[2005];
signed main()
{
    cin>>n;
    for(int i=1;i<=n;i++)
    {
        for(int j=i;j<=n;j++)
        {
            cin>>a[i][j];
            a[j][i]=a[i][j];
        }
    }   
    for(int i=1;i<=n;i++)
    {
        for(int j=1;j<=n;j++)
        {
            if(a[i][j]==(i^j)) d[i].insert(j);
            if(a[i][j]==i&&i!=j) ling[i].insert(j);
        }
    }
    for(int i=1;i<=n;i++)
        for(auto j:ling[i])
            for(auto k:d[j])
                d[i].erase(k);
    
    for(int i=1;i<=n;i++)
        for(auto j:d[i])
            if(i<j) cout<<i<<' '<<j<<endl;
    return 0;
}