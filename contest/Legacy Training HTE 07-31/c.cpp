#include <cstdio>
#include <vector>

const int MAXN = 5e3 + 114;
const int MAXM = 1.3e7 + 114514;
int head[MAXN], nxt[MAXM], to[MAXM], cnt;
int color[MAXN], vis[MAXN], finalcolor[MAXN];
std::vector<int> v1, v3, root, c1, c2, c3;

void addedge(int u, int v){nxt[++cnt] = head[u];head[u] = cnt;to[cnt] = v;}
bool dfs(int u)
{
    if(color[u] == 1) v1.push_back(u);
    if(color[u] == 3) v3.push_back(u);
    for(int i = head[u]; i; i = nxt[i])
    {
        int v = to[i];
        if(color[v]) {if(color[v] == color[u]) return false;}
        else
        {
            color[v] = color[u] ^ 2;
            if(!dfs(v)) return false;
        } 
    }
    return true;
}

template<typename T> void swp(T &a, T &b){T t = a;a = b;b = t;}

int main(void)
{
    int n, m, n1, n2, n3;
    scanf("%d%d%d%d%d", &n, &m, &n1, &n2, &n3);
    for(int i = 1; i <= m; i++)
    {
        int u, v;
        scanf("%d%d",&u, &v);
        addedge(u, v);
        addedge(v, u);
    }
    color[1] = 1;
    if(!dfs(1)) return printf("-1"), 0;
    if(v3.size() != n3) swp(v1, v3);
    if(v3.size() != n3 || v1.size() != n1 + n2) return printf("-1"), 0;
    int cnt1 = 0, cnt2 = 0, cnt3 = 0;
    for(auto j : v1)
    {
        if(cnt1 < n1) cnt1++, c1.push_back(j), finalcolor[j] = 1;
        else cnt2++, c2.push_back(j), finalcolor[j] = 2;
    }
    for(auto j : v3) c3.push_back(j), finalcolor[j] = 3;
    for(int i = 1; i <= n; i++) printf("%d ", finalcolor[i]);
    return 0;
}