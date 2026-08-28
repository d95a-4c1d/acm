#include <bits/stdc++.h>

using namespace std;
#define int long long
constexpr int MAXN=1e3+10, MAXM=MAXN*MAXN/2, inf=0x3f3f3f3f3f3f3f3f;
struct {
    int nxt, to, w, c;
} e[MAXM]; int head[MAXN], tot=1;
void add(int u, int v, int w, int c) {
    e[++tot]={head[u],v,w,c}; head[u]=tot;
}

int vis[MAXN], h[MAXN], dis[MAXN], from[MAXN], p[MAXN], flow[MAXN];
int n, m, s, t;

void spfa() {
    for (int i=1; i<=n; ++i) h[i]=inf;
    h[s]=0; queue<int> q; q.push(s); vis[s]=1;
    while (q.size()) {
        int u=q.front(); q.pop(); vis[u]=0;
        for (int i=head[u]; i; i=e[i].nxt) {
            int v=e[i].to, w=e[i].w, c=e[i].c;
            if (w && h[v]>h[u]+c) {
                h[v]=h[u]+c;
                if (!vis[v]) {
                    q.push(v); vis[v]=1;
                }
            }
        }
    }
}


struct node {
    int u, w;
    bool operator< (const node& rhs) const {
        return w>rhs.w;
    }
};
bool dijkstra() {
//    for (int i=1; i<=n; ++i) dis[i]=inf, vis[i]=0;
	memset(dis,0x3f,sizeof(int)*(n+5));
    memset(vis,0,sizeof(int)*(n+5));
    priority_queue<node> q; q.push({s,0});
    dis[s]=0, flow[s]=inf;
    while (q.size()) {
        int u=q.top().u; q.pop();
        if (vis[u]) continue;
        vis[u]=1;
        for (int i=head[u]; i; i=e[i].nxt) {
            int v=e[i].to, w=e[i].w, c=e[i].c+h[u]-h[v];
            if (w && dis[v]>dis[u]+c) {
                dis[v]=dis[u]+c;
                from[v]=u, p[v]=i, flow[v]=min(flow[u],w);
                if (!vis[v]) q.push({v,dis[v]});
            }
        }
    }
    return dis[t]<inf;
}
int primal_dual() {
    int maxflow=0, mincost=0;
    spfa();
    while (dijkstra()) {
        int delta=flow[t]; 
        maxflow+=delta, mincost+=(dis[t]-h[s]+h[t])*delta;
        for (int i=t; i!=s; i=from[i])
            e[p[i]].w-=delta, e[p[i]^1].w+=delta;
        for (int i=1; i<=n; ++i) h[i]+=dis[i];
    }
    return mincost;
}

signed main() {
    freopen("P6577_5.in","r",stdin);
    ios::sync_with_stdio(false);
    cin.tie(nullptr), cout.tie(nullptr);
    cin>>n>>m;
    s=2*n+1, t=2*n+2;
    int u, v, w;
    for (int i=1; i<=m; ++i) {
        cin>>u>>v>>w;
        add(u,n+v,1,-w),add(n+v,u,0,w);
    }
    for (int i=1; i<=n; ++i) {
        add(s,i,1,0); add(i,s,0,0);
        add(i+n,t,1,0); add(t,i+n,0,0);
    }
    n=n*2+2;
    cout<<-primal_dual()<<'\n';
    n=n/2-1;
    for (int i=n+1; i<=2*n; ++i) {
        for (int j=head[i]; j; j=e[j].nxt) {
            int v=e[j].to, w=e[j].w;
            // cout<<i<<' '<<v<<' '<<w<<'\n';
            if (v<=n && w==1) {
                cout<<v<<' '; break;
            }
        }
    }
}