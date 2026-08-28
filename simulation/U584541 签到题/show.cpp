#include <bits/stdc++.h>
using namespace std;
int a[1000000+1];
int n;
int main(void)
{
    cin>>n;
    for(int i=1;i<=n;i++)
    {
        int x;
        cin>>x;
        a[x]=i;
    
    }
    for(int i=1;i<=n;i++)
    {
        cout<<a[i]<<" ";
    }
    return 0;    
}