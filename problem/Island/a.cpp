#include <iostream>
#include <array>
#include <stack>
#include <forward_list>
#include <list>
#include <utility>
#include <algorithm>
using namespace std;
/*
1.找连通块 (找环)
2.DP
*/
struct edge{int to, len;};
struct node{int v, val, dis;};
const int MAXN = 1e6 + 5;
array<forward_list<edge>, MAXN> e;

void add(int u, int v, int w)
{ e[u].push_front(edge{v, w});}

array<bool, MAXN> instk, incycle, vis;
forward_list<int> stk;
void find_cycle(int u)
{
    if(vis[u]) return;
    stk.push_front(u), vis[u] = instk[u] = true;
    for(auto i : e[u])
    {
        if(!instk[i.to]) find_cycle(i.to);
        else
        {
            int p = i.to;
            for(int x : stk)
            {
                cycle.push_front({x, 0, 0});
                incycle[x] = true;
                if(x == p) break;
            }
        }
    }
    instk[u] = false, stk.pop_front();
}

int farthest(int u, int fa)
{
    int ans = 0;
    for(auto i : e[u]) if(!incycle[i.to] && i.to != fa)
        ans = max(farthest(i.to, u) + i.len, ans);
}

forward_list<pair<int, int>> a;
void getval(int u, int fa)
{
}