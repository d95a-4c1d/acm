#include<bits/stdc++.h>
using namespace std;
#define ll long long
using ull = size_t;
map <pair<ll, ll>,ll> mp;
const ll b = 127;
const ll mod1 = 1e9 + 7;
const ll mod2 = 1e9 + 9;
int main(){
    ll n;
    cin>>n;
    for(ll i=1;i<=n;i++){
        string s;
        cin>>s;
        ll tmp1 = 0, tmp2 = 0;
        for(ll j=(ll)s.size()-1;j>=0;j--){
            tmp1 = (tmp1*b + s[j]) % mod1;
            tmp2 = (tmp2*b + s[j]) % mod2;
            mp[make_pair(tmp1, tmp2)]++;
        }
    }
    cout<<mp.size();
    return 0;
}