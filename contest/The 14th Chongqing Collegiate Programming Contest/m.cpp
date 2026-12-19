#include<bits/stdc++.h>
using namespace std;
#define ll long long
ll a[200003];
ll lowbit(ll x){
    return x&(-x);
}
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T=1;
    cin>>T;
    while(T--){
        ll n, ans = 0;
        cin>>n;
        for(ll i=1;i<=n;i++){
            cin>>a[i];
            a[i]=lowbit(a[i]);
        }
        sort(a+1,a+1+n);
        for(ll i=2;i<=n;++i){
            ans+=a[i];
        }
        ans+=(unique(a+1,a+1+n)-(a+1)-1)*a[1];
        cout<<ans<<"\n";
    }
    return 0;
}