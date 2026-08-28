#include <iostream>
#include <vector>
#include <memory>
#include <queue>
#include <algorithm>
using namespace std;

const int INF = 0x3f3f3f3f;

struct Dinic
{
    char get_01c()
    {
        char c=getchar();
        while (c!='0' and c!='1')
            c=getchar();
        return c;
    }

    struct Edge
    {
        int v, w, nxt;
    };

    int n, k, s, t,tot;
    vector<int> dep;
    
    vector<Edge> edges;
    vector<int> head;
    vector<int> Now;

    int fin_ans;
    void addedge(int u, int v, int w)
    {
        edges.emplace_back(Edge{u, 0, head[v]});
        head[v] = edges.size()-1;
        edges.emplace_back(Edge{v, w, head[u]});
        head[u] = edges.size()-1;
    }

    bool bfs(void)
    {
        queue<int> q;
        q.push(s);
        for (int i = 0; i < tot; ++i)
            dep[i] = i == s ? 0 : INF;
        for (int i = 0; i < tot; ++i)
            Now[i]=head[i];
        while (!q.empty())
        {
            int u = q.front();
            q.pop();
            for (int i = head[u];i!=-1;i=edges[i].nxt)
            {
                Edge &now=edges[i];
                if(now.w==0)continue;
                if(dep[now.v]!=INF)continue;

                dep[now.v]=dep[u]+1;
                q.push(now.v);
            }
        }
        if(dep[t]==INF)return false;
        return true;
    }
    int dfs(int now,int infl)
    {
        int ans=0;
        if(now==t)return infl;
        for(int i=Now[now];i!=-1;i=edges[i].nxt)
        {
            Edge &E=edges[i];
            Now[now]=i;
            if(E.w==0)continue;
            if(dep[E.v]!=dep[now]+1)continue;

            int nt=dfs(E.v,min(infl,E.w));
            ans+=nt;
            infl-=nt;
            E.w-=nt;
            edges[i^1].w+=nt;

            if(infl==0)break;
        }
        return ans;
    }

    int front_edge;
    int solve(int cnt)
    {
        for(int i=0;i<front_edge;i++)
        {
            if(i&1)
            {edges[i].w=1;}
            else
            {edges[i].w=0;}
        }
        for(int i=front_edge;i<(int)edges.size();i++)
        {
            if(i&1)
            {edges[i].w=cnt;}
            else
            {edges[i].w=0;}
        }
        int ans=0;
        while (bfs())
        {
            ans+=dfs(s,INF);
        }
        return ans;
    }

    Dinic(int n, int k)
    {
        tot=n+k+2;
        dep.resize(tot);
        head.resize(tot);
        for(int i=0;i<tot;i++)head[i]=-1;
        Now.resize(tot);
        edges.clear();

        s=n+k;
        t=n+k+1;
        
        vector<int> fp;
        fp.resize(tot);


        for(int i=0;i<n;i++)
            addedge(s,i,1);
        for(int i=0;i<n;i++)
        {
            for(int j=0;j<k;j++)
            {
                char c=get_01c();
                if(c=='1')
                    addedge(i,n+j,1);
            }
        }
        front_edge=edges.size();
        for(int i=0;i<k;i++)
            addedge(i+n,t,0);
        
        int l=0,r=n/k;
        while(l<r)
        {
            int mid=(l+r+1)>>1;
            if(solve(mid)==mid*k)
                l=mid;
            else
                r=mid-1;
        }
        fin_ans=l;
    }
};

signed main()
{
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    int T;
    scanf("%d",&T);
    while(T--)
    {
        int n,k;
        scanf("%d%d",&n,&k);
        Dinic solver(n,k);

        printf("%d\n",solver.fin_ans);
    }
}