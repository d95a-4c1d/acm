#include<bits/stdc++.h>
using namespace std;
#define ll long long
ll a[200004];
ll s[200005];
ll n;
ll ans[200005];
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    ll T=1;
    cin>>T;
    while(T--){
        cin>>n;
        for(ll i=1;i<=n;i++){
            cin>>a[i];
            ans[i]=0;
        }
        sort(a+1,a+1+n);
        s[0]=0;
        for(ll i=1;i<=n;i++) s[i]=s[i-1]+a[i];
        for(ll i=n;i>=3;i--){
            ll l=0,r=i-1;
            ll mid;
            while(l<=r){
                mid=(l+r)>>1;
                if(s[i-1]-s[mid]<=a[i]) r=mid-1;
                else l=mid+1;
            }
            // if(T==1&&i==n) cout<<r<<" dzk"<<l<<"\n";
            if(r<0) continue;
            ll t=(i-1)-(r)+1;
            if(!ans[t]&&t>=3) ans[t]=i;
        }
        for(ll i=1;i<=n;i++){
            if(ans[i]){
                if(ans[i-1]>ans[i]){
                    ans[i]=ans[i-1];
                }
            }else{
                if(ans[i-1]&&ans[i-1]>=i) ans[i]=ans[i-1];
                else{
                    cout<<0<<" ";
                    continue;
                }
            }
            cout<<s[ans[i]]-s[ans[i]-i]<<" ";
        }
        cout<<"\n";
    }
    return 0;
}