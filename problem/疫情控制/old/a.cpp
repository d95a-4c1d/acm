#include <cstdio>
#include <vector>
#include <algorithm>
typedef long long ll;
struct edge{ll w, v;};
const int MAXN = 5e5 + 114;
std::vector<edge> e[MAXN];
std::vector<int> armlist;
void addedge(int u, int v, ll w){ e[u].push_back({w, v});}
ll army[MAXN], tmparmy[MAXN], d[MAXN], deep[MAXN];
int fa[MAXN], n;
long long l = 0, r = 0;
ll max(int a, int b){return a > b ? a : b;}
std::vector<int> gc;
void jmp(int u, ll tlimit)
{
    int x = u, t = 0;
    while(t + d[fa[x]] - d[x] <= tlimit && fa[x] != 1)
        x = fa[x], t += d[fa[x]] - d[x];
    if(fa[x] == 1 && t < tlimit)
    {
        for(auto i : e[1])
        {
            if(i.v != x && !(army[i.v] || tmparmy[i.v]) && t + d[x] + d[i.v] <= tlimit)
            {
                tmparmy[i.v] = 1;
                gc.push_back(i.v);
            }
        }
    }
    else
    {
        tmparmy[x] = 1;
        gc.push_back(x);
    }
}
void clearjmp(void){
    for(int i : gc) if(!army) tmparmy[i] = 0;
    gc.clear();
}
void predfs(int u, int pa)
{
    r = max(r, d[u]);
    fa[u] = pa;
    for(auto i : e[u])
    {
        if(i.v == pa) continue;
        d[i.v] = d[u] + i.w;
        predfs(i.v, u);
    }
}
bool locked(int u, int fa)
{
    if(tmparmy[u] || army[u]) return true;
    if(e[u].size() == 1 && u != 1) return false;
    for(auto i : e[u]) if(i.v != fa) if(!locked(i.v, u)) return false;
    return true;
}
bool check(ll k)
{
    clearjmp();
    for(auto i : armlist) jmp(i, k);
    return locked(1, 1);
}
int main(void)
{
    scanf("%d", &n);
    for(int i = 2; i <= n; i++)
    {
        int u, v, w; scanf("%d%d%d", &u, &v, &w);
        addedge(u, v, w), addedge(v, u, w);
    }
    predfs(1, 1);
    int m; scanf("%d", &m);
    for(int i = 1; i <= m; i++)
    {
        int p; scanf("%d", &p);
        armlist.push_back(p);
        army[p] = 1;
    }
    std::sort(armlist.begin(), armlist.end());
    while(l < r)
    {
        ll m = (l + r) / 2;
        check(m) ? r = m : l = m + 1;
    }
    return printf("%d\n", l), 0;
}