#include<bits/stdc++.h>
using namespace std;
#define ll long long
ll a[400005];
ll m[400005];

ll n;
ll cnt=0;
set<ll> e[800005];
void dfs(ll l,ll r){
    // for(ll i=1;i<=2*n;i++) cout<<a[i]<<" ";
    // cout<<'\n';
    if(l+1==r){
        m[l]=r;
        m[r]=l;
        for(ll i=1;i<=2*n;i++){
            if(m[i]>i) cout<<'(';
            else cout<<')';
        }
        
        cout<<"\n";
        return;
    }
    if(a[l]!=a[l+1]){
        m[l]=l+1;m[l+1]=l;
        cnt++;

        dfs(l+2,r);
    }else{
        m[l]=r;m[r]=l;
        cnt++;

        dfs(l+1,r-1);
    }
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    ll T=1;
    cin>>T;
    while(T--){

        cin>>n;
        cnt=2*n;
        for(ll i=1;i<=2*n;i++){
            e[i].clear();
        }
        for(ll i=1;i<=2*n;i++){
            cin>>a[i];
            f[i]=i;
        }
        dfs(1,2*n);

    }
    return 0;
}