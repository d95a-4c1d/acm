#include <cstdio>
#include <queue>
#include <utility>
using std::pair;
const int MAXN = 2007;
const int INF  = 0x3f3f3f3f;
struct pos
{
    int x, y;
    pos up(void) { return {x, y+1};}
    pos dn(void) { return {x, y-1};}
    pos lt(void) { return {x-1, y};}
    pos rt(void) { return {x+1, y};}
};

int &f(pos p, int dir)
{
    static int dp[MAXN][MAXN][4];
    return dp[p.x][p.y][]
}

int min(int a, int b){return a < b ? a : b;}

void BFS(pos s)
{
    static int vis[MAXN][MAXN];
    std::queue<pos> q;
    q.push(s);
    while(!q.empty())
    {
        pos u = q.front();
        q.pop();
        if(vis[u.x][u.y]) continue;
        vis[u.x][u.y] = 1;
        
    }
}