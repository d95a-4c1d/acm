#include<bits/stdc++.h>
#define int long long
using namespace std;

signed main()
{
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    int T;
    cin>>T;
    while(T--)
    {
        int n;
        cin>>n;
        if(n%2==0)
        {
            cout<<"Yes\n"<<n/2<<' '<<n/2<<'\n';
        }
        else
        {
            cout<<"No\n";
        } 
    }
    return 0;
}