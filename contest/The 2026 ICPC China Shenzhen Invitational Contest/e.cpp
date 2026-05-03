#include<bits/stdc++.h>
using namespace std;

int main()
{
    int T;
    cin>>T;
    while(T--)
    {
        int n,c;
        cin>>n;
        string a,b;
        cin>>a>>b>>c;
        vector<int> sa,sb,ba,bb,da,db;
        for(int i=0;i<n;i++)
        {
            if(a[i]=='1'&&i+1>=c) ba.push_back(i+1);
            if(b[i]=='1'&&i+1>=c) bb.push_back(i+1);
            if(a[i]=='2') da.push_back(i+1);
            if(b[i]=='2') db.push_back(i+1);
            if(a[i]=='1'&&i+1<c) sa.push_back(i+1);
            if(b[i]=='1'&&i+1<c) sb.push_back(i+1);
        }
        if(sa.size()<=1)
        {
            cout<<"Yes\n";
            continue;
        }
        if(sb.size()==1)
        {
            if(!bb.empty())
            {
                cout<<"Yes\n";
                continue;
            }
            if(db.size()&&da.size()&&db[db.size()-1]>da[0])
            {
                cout<<"Yes\n";
                continue;
            }
            if(!db.size()&&sb[0]>sa[0])
            {
                cout<<"Yes\n";
                continue;
            }
        }
        if(!sb.size()&&(bb.size()||db.size()&&da.size()&&db[db.size()-1]>da[0]))
        {
            cout<<"Yes\n";
            continue;
        }
        if(sa.size()-sb.size()>1)
        {
            //cout<<111;
            cout<<"No\n";
            continue;
        }
        int x=0,y=0,pos=ba.size()-1;
        for(int i=bb.size()-1;i>=0&&pos>=0;i--)
            if(ba[pos]>bb[i]) --pos,x++;
        pos=da.size()-1;
        for(int i=db.size()-1;i>=0&&pos>=0;i--)
            if(da[pos]>db[i]) pos--,y++;
            //cout<<y<<endl;
        if((int)sa.size()-(x+min(((int)bb.size()-x),y))>1)
        {
            //cout<<sa.size()<<' '<<x<<' '<<bb.size()<<endl;
            cout<<"No\n";
            continue;
        }
        cout<<"Yes\n";
    }
    return 0;
}