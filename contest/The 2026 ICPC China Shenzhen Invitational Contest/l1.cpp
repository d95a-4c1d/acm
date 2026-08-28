#include<bits/stdc++.h>
#define ll long long
using namespace std;
double f[3002],q[3002];
struct pp{
    ll p,v,w;
    ll id;
}p[3002];
bool cmp(pp x,pp y){
    return x.v<y.v;
}
int main(){
    ll T=1;
    cin>>T;
    while(T--){
        ll n,m;
        cin>>n>>m;
        for(ll i=1;i<=n;i++){
            cin>>p[i].p>>p[i].v>>p[i].w;
        }
        for(ll i=0;i<=m;i++){
            f[i]=0.0;
        }
        sort(p+1,p+1+n,cmp);
        for(ll i=1;i<=n;i++){
            for(ll j=m;j>=p[i].w;j--){
                double rp=(double)p[i].p/100.0;
                f[j]=max(f[j],f[j-p[i].w]*(1.0-rp)+rp*(double)p[i].v*1.0);
            }
            //  printf("%.9lf\n",f[10]);c
        }

        printf("%.12lf\n",f[m]);
        // cout<<f[m]<<"\n";
        // cout<<"\n";
    }

    return 0;
}