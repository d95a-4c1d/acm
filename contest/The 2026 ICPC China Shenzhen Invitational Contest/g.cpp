#include<bits/stdc++.h>
#define ll long long
using namespace std;
string s;
map<pair<ll,ll>,ll>mp;
int main(){
    ll T=1;
    cin>>T;
    while(T--){
        ll n,m,sx,sy;
        ll cnt=0;
        cin>>n>>m>>sx>>sy;
        s="";
        if(m%2==0){
            swap(n,m);
        }
        if(n%2==0){
            mp[make_pair(1,1)]=cnt;
            s+='R';
            ll tmpx=1,tmpy=1;
            tmpy++;
            for(ll i=1;i<=n/2;i++){
                for(ll j=1;j<m-1;j++){
                    s+='R';
                    mp[make_pair(tmpx,tmpy)]=++cnt;
                    tmpy++;
                    
                }
                s+='D';
                mp[make_pair(tmpx,tmpy)]=++cnt;;
                tmpx++;
                for(ll j=1;j<m-1;j++){
                    s+='L';
                    mp[make_pair(tmpx,tmpy)]=++cnt;
                    tmpy--;
                    
                }
                if(i!=n/2){
                    s+='D';
                    mp[make_pair(tmpx,tmpy)]=++cnt;
                    tmpx++;
                    
                }
                else{
                    s+='L';
                     mp[make_pair(tmpx,tmpy)]=++cnt;
                    tmpy--;
                   
                }
            }
            for(ll i=1;i<n;i++){
                s+='U';
                mp[make_pair(tmpx,tmpy)]=++cnt;
                tmpx--;
            }
            // cout<<s;
            for(ll i=1;i<=n*m-1;i++){
                ll x,y;
                cin>>x>>y;
                while(sx!=x||sy!=y){
                    if(s[mp[make_pair(sx,sy)]]=='U'){
                        sx--;
                        cout<<'U';
                       // cout.flush();
                    }else if(s[mp[make_pair(sx,sy)]]=='D'){
                        sx++;
                        cout<<'D';
                        // cout.flush();
                    }else if(s[mp[make_pair(sx,sy)]]=='L'){
                        sy--;
                        cout<<'L';
                        // cout.flush();
                    }else{
                        sy++;
                        cout<<'R';
                        // cout.flush();
                    }
                }
                cout<<"\n";
                // cout.flush();
            }
        }else{
            mp[make_pair(1,1)]=cnt;
            s+='R';
            ll tmpx=1,tmpy=1;
            tmpy++;
            for(ll i=1;i<=n/2;i++){
                for(ll j=1;j<m-1;j++){
                    s+='R';
                    mp[make_pair(tmpx,tmpy)]=++cnt;
                    tmpy++;
                    
                }
                s+='D';
                mp[make_pair(tmpx,tmpy)]=++cnt;;
                tmpx++;
                for(ll j=1;j<m-1;j++){
                    s+='L';
                    mp[make_pair(tmpx,tmpy)]=++cnt;
                    tmpy--;
                    
                }
                if(i!=n/2){
                    s+='D';
                    mp[make_pair(tmpx,tmpy)]=++cnt;
                    tmpx++;
                    
                }
                else{
                    s+='L';
                     mp[make_pair(tmpx,tmpy)]=++cnt;
                    tmpy--;
                   
                }
            }
            for(ll i=1;i<n;i++){
                s+='U';
                mp[make_pair(tmpx,tmpy)]=++cnt;
                tmpx--;
            }
        }
    }
    return 0;
} 