#include <bits/stdc++.h>
using namespace std;
vector <int> e[1500];
int x[10005],y[10005],z[10005];
int n,h,r,flag;
bool vis[100005];
bool bulid(int i,int j){
    long long dis = 1ll * (x[i] - x[j]) * (x[i] - x[j]) + 1ll * (y[i] - y[j]) * (y[i] - y[j]) + 1ll * (z[i] - z[j]) * (z[i] - z[j]);
    return dis <= 4ll * r * r;
}
void add(int X,int Y){
    e[X].push_back(Y);
    e[Y].push_back(X);
}
void dfs(int now){
    vis[now] = 1;
    if (h - z[now] <= r) {
    flag = 1;
    return ;
    }
    if (flag == 1) return ;
    for (int i = 0; i < e[now].size(); ++i)
    if (!vis[e[now][i]])
    dfs(e[now][i]);
}
int main(){
    int T;
    scanf("%d",&T);
    while(T--){
        flag = 0;
        scanf("%d%d%d",&n,&h,&r);
        memset(vis,0,sizeof(vis));
        for (int i = 1; i <= n; ++i)
            e[i].clear();
        for (int i = 1; i <= n; ++i)
        scanf("%d%d%d",&x[i],&y[i],&z[i]);
        for (int i = 1; i <= n; ++i)
            for (int j = 1; j <= i; ++j)
                if (i != j && bulid(i,j))
                    add(i,j);
        for (int i = 1; i <= n; ++i)
            if (z[i] - 0 <= r && !vis[i]){
                dfs(i);
            }
        if (flag == 1) printf("Yes\n");
        else printf("No\n");
    }
    return 0;
}