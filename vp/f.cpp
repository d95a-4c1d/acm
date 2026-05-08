#include<bits/stdc++.h>
using namespace std;
#define ll long long
ll a[1000005];
ll b[1000005];
ll ans;
void d(ll l,ll r){
    if(l>=r) return;
    ll mid=(l+r)>>1;
    d(l,mid);d(mid+1,r);
    ll pos1=l,pos2=mid+1;
    ll cnt=l;
    while(pos1<=mid&&pos2<=r){
        if(a[pos1]<=a[pos2]){
            b[cnt]=a[pos1];
            cnt++;
            pos1++;
        }else{
            b[cnt]=a[pos2];
            ans+=mid-pos1+1;
            cnt++;pos2++;
        }
    }
    while(pos1<=mid) b[cnt++]=a[pos1++];
    while(pos2<=r) b[cnt++]=a[pos2++];
    for(ll i=l;i<=r;i++){
        a[i]=b[i];
    }
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    ll T=1;
    cin>>T;
    while(T--){
        ll n;
        ans=0;
        cin>>n;
        string s;
        cin>>s;
        if(n%2){
            ll cnt1=0;
            for(ll i=0;i<n/2;i++){
                if(s[i]=='?') s[i]='1';
                if(s[i]=='1') cnt1++;
            }
            ll cnt2=0;
            for(ll i=(n+1)/2;i<n;i++){
                if(s[i]=='?') s[i]='0';
                if(s[i]=='0') cnt2++;
            }
            if(s[n/2]=='?'){
                if(cnt1>=cnt2) s[n/2]='0';
                else s[n/2]='1';
            }
        }else{
            for(ll i=0;i<n/2;i++){
                if(s[i]=='?') s[i]='1';
            }
            for(ll i=(n+1)/2;i<n;i++){
                if(s[i]=='?') s[i]='0';
            }
        }
        for(ll i=1;i<=n;i++){
            a[i]=s[i-1]-'0';
        }
        d(1,n);
        cout<<ans<<"\n";
    }
    return 0;
}