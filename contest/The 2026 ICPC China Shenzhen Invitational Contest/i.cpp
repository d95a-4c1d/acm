#include<bits/stdc++.h>
using namespace std;
int ans[12]={0,1,2,3,4,5,0,6,7,8,0,0};
int main()
{
    int T;
    cin>>T;
    while(T--)
    {
        int x;
        cin>>x;
        if(x>=34||x==10||x==20||x==21||x==9)
        {
            cout<<"No"<<endl;
            continue;
        }
        else
        {
            if(x<10)
            {
                cout<<"Yes"<<endl;
                for(int i=0;i<12;i++)
                {
                    if(ans[i]==x||x==9&&ans[i]==6) cout<<0<<' ';
                    else cout<<ans[i]<<' ';
                }
                cout<<endl;
            }
            else
            {
                if(x/10>x%10)
                {
                    cout<<"No"<<endl;
                    continue;
                }
                if(x==11)
                {
                    cout<<"Yes"<<endl;
                    for(int i=0;i<12;i++) cout<<ans[i]<<' ';
                    cout<<endl;
                    continue;
                }
                if(x==22)
                {
                    cout<<"Yes"<<endl;
                    ans[11]=1;
                    for(int i=0;i<12;i++) cout<<ans[i]<<' ';
                    cout<<endl;
                    continue;
                }
                if(x==33)
                {
                    cout<<"Yes"<<endl;
                    ans[10]=1;ans[11]=2;
                    for(int i=0;i<12;i++) cout<<ans[i]<<' ';
                    cout<<endl;
                    continue;
                }
                cout<<"No"<<endl;
            }
        }
    }
    return 0;
}