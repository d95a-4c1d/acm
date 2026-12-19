#include<bits/stdc++.h>
#define int long long
using namespace std;

signed main()
{
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    int T;
    cin>>T;
    while(T--)
    {
        int n,m,x,y,z;
        cin>>n>>m>>x>>y>>z;
        int cnt=(n+m-1)/n;
        vector<int> a(cnt*n+10),b(m+10);
        for(int i=1;i<=n;i++)
        {
            cin>>a[i];
            for(int j=i+n;j<=cnt*n;j+=n)
                a[j]=a[i];
        }
        for(int i=1;i<=m;i++) cin>>b[i];
        int ans=0;
        vector<vector<int>> f(m+10,vector<int>(n+10)),minn(m+10,vector<int>(cnt*n+10,0x3f3f3f3f));
        f[0][0]=0;
        for(int i=0;i<=cnt*n;i++) minn[0][i]=0;
        for(int i=1;i<=m;i++)
        {
            for(int j=i;j<=cnt*n;j++) //<=??
            {
                f[i][j]=minn[i-1][j-1]+abs(a[j]-b[i]);
                //cout<<i<<' '<<j<<' '<<f[i][j]<<' ';
                minn[i][j]=min(f[i][j],minn[i][j-1]);
                //cout<<minn[i][j]<<endl;
            }
        }
        ans+=cnt*x+(cnt*n-m)*z;
        int res=minn[m][m];
        for(int i=m+1;i<=cnt*n;i++) res=min(res,minn[m][i]);
        ans+=res*y;
        cout<<ans<<'\n';
        /*cout<<cnt<<endl;
        cout<<"min:"<<res<<endl;*/
    }
    return 0;
}