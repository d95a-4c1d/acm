#include<bits/stdc++.h>
using namespace std; 
int main()
{
    int x,n,ans=0;
    cin>>x>>n;
    int s=x;
    for(int i=n;i>=0;i--)
    {
        if(s>5)
        {
            i-=2;
            s=0;
        }
        else
        {
            ans+=250;
            s+=1;
        }
    }
    cout<<ans;
    return 0;
}