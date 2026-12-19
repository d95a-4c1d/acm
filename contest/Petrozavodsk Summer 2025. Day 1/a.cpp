#include<bits/stdc++.h>
#define int long long
using namespace std;

signed main()
{
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    int n;
    cin>>n;
    vector<int> a(n+1,0),b(n+1,0),sa(n+1,0),sb(n+1,0),ssa(n+1,0),ssb(n+1,0);
    for(int i=1;i<=n;i++) 
    {
        cin>>a[i];
        sa[i]=sa[i-1]+a[i];
        ssa[i]=ssa[i-1]+sa[i];
    }
    for(int i=1;i<=n;i++) 
    {
        cin>>b[i];
        sb[i]=sb[i-1]+b[i];
        ssb[i]=ssb[i-1]+sb[i];
    }
    int k=2;
    while(k<=2*n)
    {
        if(k<=n) cout<<ssa[k-1]+ssb[k-1]<<'\n';
        else 
        {
            int i=k-n;
            cout<<(i-1)*sa[n]+n*sb[i-1]+ssa[n]-ssa[i-1]+i*sb[n]-n*sb[i-1]+ssb[n-1]-ssb[i-1]<<'\n';
        }
        k++;
    }
    return 0;
}