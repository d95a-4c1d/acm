#include<bits/stdc++.h>
#define int long long
using namespace std;
int T;
signed main()
{
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    cin>>T;
    while(T--)
    {
        int n;
        cin>>n;
        vector<int> x(n+1),s(n+1);
        for(int i=0;i<n;i++)
        {
            cin>>x[i];
            if(i) s[i]=s[i-1]+x[i];
            else s[i]=x[i];
        }
        
        if(n==1) {cout<<"NO\n";continue;}
        if(n==2) {cout<<"YES\n";continue;}

        if(n%2==1)
        {
            int va=s[n/2-1],vb=s[n-1]-s[n/2];
            if(va>vb) cout<<"YES\n";
            else 
            {
                if(va==vb) 
                {
                    bool f=false;
                    for(int i=0;i<n/2;i++)
                    {
                        if(x[i]==x[n-1-i]) continue;
                        if(x[i]>x[n-1-i]) f=true;
                        break;
                    }
                    if(!f) cout<<"NO\n";
                    else cout<<"YES\n";
                }
                else cout<<"NO\n";
            }
           // cout<<va<<' '<<vb<<'\n';
        }
        else
        {
            int va=s[n/2-1],vb=s[n-1]-s[n/2];
            if(va>=vb) cout<<"YES\n";
            else cout<<"NO\n";
        }
    }
    return 0;
}