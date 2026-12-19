#include<bits/stdc++.h>
using namespace std;
#define ll long long
ll a[300004];
ll d[300005];
ll pre[300005][21];
ll f[300005];
struct pp{
    ll to,next;
}p[300006];
ll n,m,head[300005],cnt;
void add(ll x,ll y){
    p[++cnt].to=y;
    p[cnt].next=head[x];
    head[x]=cnt;
}
void dfs(ll x,ll fa){
    d[x]=d[fa]+1;
    pre[x][0]=fa;
    for(ll i=1;i<=20;i++){
        pre[x][i]=pre[pre[x][i-1]][i-1];
    }
    bool fl=0;
    ll mn1=0x7ffffff,mn2=0x7ffffff;
    ll idx1=0,idx2=0;
    for(ll i=head[x];i;i=p[i].next){
        ll t=p[i].to;
        if(t!=fa){
            dfs(t,x);
            fl=1;
            if(a[t]<mn1){
                mn2=mn1;idx2=idx1;
                mn1=a[t];idx1=t;
            }else if(a[t]<mn2){
                mn2=a[t];idx2=t;
            }
        }
    }
    if(fl){
        a[x]=min(a[x],(mn1+mn2));
    }
}
void dfs1(ll x,ll fa,ll cst){
    f[x]=f[fa]+cst;
    ll mn1=0x7ffffff,mn2=0x7ffffff;
    ll idx1=0,idx2=0;
    for(ll i=head[x];i;i=p[i].next){
        ll t=p[i].to;
        if(t==fa) continue;
        if(a[t]<mn1){
            mn2=mn1;idx2=idx1;
            mn1=a[t];idx1=t;
        }else if(a[t]<mn2){
            mn2=a[t];idx2=t;
        }
    }
    for(ll i=head[x];i;i=p[i].next){
        ll t=p[i].to;
        if(t==fa) continue;
        if(t!=idx1){
            dfs1(t,x,mn1);
        }else dfs1(t,x,mn2);
    }
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    ll T=1;
    cin>>T;
    while(T--){
        cin>>n>>m;
        cnt=0;
        for(ll i=1;i<=n;i++){
            cin>>a[i];
            head[i]=0;
        }
        for(ll i=1;i<n;i++){
            ll x,y;
            cin>>x>>y;
            add(x,y);
            add(y,x);
        }
        d[0]=0;
        dfs(1,0);
        dfs1(1,0,0);
        // for(ll i=1;i<=n;i++) cout<<d[i]<<" ";
        while(m--){
            ll x,y;
            cin>>x>>y;
            ll tmp=x;
            if(d[y]>=d[x]){
                cout<<-1<<"\n";
                continue;
            }
            ll gp=d[x]-d[y];
            for(ll i=0;i<=20;i++){
                if(gp&(1<<i)) x=pre[x][i];
            }
            if(x!=y){
                cout<<-1<<"\n";
                continue;
            }
            cout<<f[tmp]-f[y]<<"\n";
        }
    }
    return 0;
}