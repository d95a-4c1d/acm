    #include<bits/stdc++.h>
    #define int long long
    #define ll long long

    using namespace std;
    ll f[4099][1003];
    ll find(ll x,ll c){
        if(f[c][x]==x) return x;
        else return f[c][x]=find(f[c][x],c);
    }
    void dfs(ll w,ll u,ll v){
        f[w][find(u,w)]=find(v,w);
        for(ll i=0;i<12;i++){
            if(((1ll<<i)&w)){
                ll nw=(w^(1ll<<i));
                if(find(u,nw)!=find(v,nw)){
                    // cout<<nw<<"\n";
                    dfs(nw,u,v);
                }
            }
        }
    }
    signed main()
    {
        ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
        int T;
        cin>>T;
        while(T--)
        {
            ll n,q;
            cin>>n>>q;
            for(ll i=0;i<4096;i++){
                for(ll j=1;j<=n;j++){
                    f[i][j]=j;
                }
            }
            ll ans=0;
            while(q--){
                char x;
                ll u,v,w;
                cin>>x;
                if(x=='+'){
                    cin>>u>>v>>w;
                    if(find(u,w)!=find(v,w)) dfs(w,u,v);
                }else{
                    cin>>u>>v;
                    ll res=-1;
                    ll ms=0;
                    for(ll i=11;i>=0;i--){
                        if(find(u,(ms|(1<<i)))==find(v,ms|(1<<i))){
                            ms|=(1<<i);
                        }else if(find(u,ms)==find(v,ms)){
                            ;
                        }else{
                            ms=-1;break;
                        }
                    }
                    ans+=ms;
                }
            }
            cout<<ans<<"\n";

        }
        return 0;
    }