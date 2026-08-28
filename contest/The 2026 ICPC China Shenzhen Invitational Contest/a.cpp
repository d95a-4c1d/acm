#include<bits/stdc++.h>
#define ll long long
using namespace std;
int main(){
    ll T=1;
    cin>>T;
    while(T--){
        ll n;
        cin>>n;
        ll x=n/97,y=n%97;
        if(y>x*25){
            cout<<"No\n";
            continue;
        }
        cout<<"Yes\n";
        for(ll i=1;i<=x;i++){
            if(y>=25){
                cout<<'z';
                y-=25;
            }else if(y){
                cout<<(char)('a'+y);
                y=0;
            }else cout<<'a';
        }
        cout<<"\n";
    }
    return 0;
}