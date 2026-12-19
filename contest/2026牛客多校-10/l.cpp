#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define mod 998244353
double eps=1e-9;
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll T;
    cin>>T;
    while(T--){
        double m,c,r;
        cin>>m>>r>>c;
        if(c<=m+eps){
            cout<<fixed<<setprecision(12)<<(double)1.0<<"\n";
            continue;
        }
        if(c<=r+eps){
            double delta=c-m;
            cout<<fixed<<setprecision(12)<<(double)(m/c)<<"\n";
            continue;
        }
        double ans=0.0;
        for(int len=c;len<=c*3;len++)
        {
            int c1=len/(m+r);
            int l1=(m+r)*c1;
            ans=max(ans,(double(c1*m+min((int)m,len-l1)))/(len));
        }
        cout<<fixed<<setprecision(12)<<ans<<"\n";
    }
    return 0;
}