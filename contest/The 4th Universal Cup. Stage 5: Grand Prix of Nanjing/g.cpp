#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=2e5+5;
int v[N],l[N];
bool cmp(int a,int b){return a>b;}
bool check(int mid,int t)
{
    if(v[mid]-l[mid]*t<0)
        return true;
    return false;
}
signed main()
{
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    int T;
    cin>>T;
    while(T--)
    {
        int n;
        cin>>n;
        
        for(int i=0;i<n;i++) cin>>v[i];
        for(int i=0;i<n;i++) cin>>l[i];
        sort(v,v+n);
        sort(l,l+n,cmp);
        int q;
        cin>>q;
        while(q--)
        {
            int t;
            cin>>t;
            int le=0,r=n;
            while(le<r)
            {
                int mid=le+r>>1;
                if(check(mid,t)) le=mid+1;
                else r=mid;
            }
            int ans=0;
            for(int i=le;i<n;i++) ans+=v[i]-l[i]*t;
            cout<<ans<<' ';
        }
        cout<<'\n';
    }
    return 0;
}