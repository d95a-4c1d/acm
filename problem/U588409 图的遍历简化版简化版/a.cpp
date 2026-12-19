#include<bits/stdc++.h>
using namespace std;
int n,m,s,b[100005];
vector<int>a[100005];
bool flag[100005];
void dfs(int now)
{
    for(int i=0;i<a[now].size();i++)
    {
        if(!flag[a[now][i]])
        {
            flag[a[now][i]]=true;
            dfs(a[now][i]);
        }
    }
}
int main()
{
    cin>>n>>m>>s;
    for(int i=1;i<=m;i++)
    {
        int u,v;
        cin>>u>>v;
        a[u].push_back(v);
        a[v].push_back(u);
    }
    dfs(s);
    cout<<b[m+1];
    return 0;
}