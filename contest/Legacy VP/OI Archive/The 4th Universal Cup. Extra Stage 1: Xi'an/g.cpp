#include<bits/stdc++.h>
using namespace std;
#define ll long long
ll a[100004];
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    ll n;
    cin>>n;
    for(ll i=1;i<=n;i++) cin>>a[i];
    sort(a+1,a+1+n);
    ll s1=0,s2=0;
    for(ll i=1;i<=n;i++){
        if(s1>=a[i]){
            s1++;
        }
        else s1--;
    }
    for(ll i=n;i>=1;i--){
        if(s2<a[i]){
            s2--;
        }
        else s2++;
    }
    cout<<s1<<" "<<s2;
    return 0;
}