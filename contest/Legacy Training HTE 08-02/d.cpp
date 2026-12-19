#include <cstdio>
#include <cstring>
#include <queue>
#include <utility>

typedef long long ll;
bool isdigit(char c)
{
    return '0' <= c && c <= '9';
}
inline ll read()
{
ll read_result=0,is_below_0=0;char now_ch=0;
while(!isdigit(now_ch))
{
is_below_0|=now_ch=='-';
now_ch=getchar();
}
while(isdigit(now_ch))
{
read_result=(read_result<<3)+(read_result<<1)+(now_ch^48);
now_ch=getchar();
}
return is_below_0?-read_result:read_result;
}

const int MAXN = 5e6 + 114;
const int MAXM = 5e6 + 114;
const int mod = 998244353;

int n, m, s, p;

int cnt;
int head[MAXN], to[MAXM], nxt[MAXM];
int in[MAXN];
void addedge(int u, int v)
{
    nxt[++cnt] = head[u];
    head[u] = cnt;
    to[cnt] = v;
    in[v]++;
}

int v[MAXN];
bool vis[MAXN];
bool key[MAXN];
int origin[MAXN];
ll sum;
void BFS(void)
{
    std::queue<std::pair<int, int>> q;
    q.push({s, p});
    while(!q.empty())
    {
        int u = q.front().first;
        v[u] = q.front().second;
        q.pop();
        if(vis[u]) continue;
        vis[u] = true;
        for(int i = head[u]; i; i = nxt[i])
            if(!vis[to[i]]) q.push({to[i], v[u] - 1});
    }
}

void topu(void)
{
    std::queue<int> q;
    q.push(s);
    while(!q.empty())
    {
        int u = q.front();
        q.pop();
        if(origin[u] && origin[u] != -1) sum += v[origin[u]];
        else if(key[u]) sum += v[u], origin[u] = u;
        for(int i = head[u]; i; i = nxt[i])
        {
            if(--in[to[i]] == 0) q.push(to[i]);
            if(origin[to[i]] == 0) origin[to[i]] = origin[u];
            else if(origin[to[i]] != origin[u]) origin[to[i]] = -1;
        }
    }
}

int pow(ll x, int k)
{
    ll tmp = 1;
    while(k)
    {
        if(k&1) tmp = tmp * x % mod;
        x = x * x % mod;
        k >>= 1;
    }
    return tmp;
}
int niyuan(int x)
{ return pow(x, mod-2);}

int main(void)
{
    n = read(), m = read(), s = read(), p = read();
    for(int i = 1; i <= m; i++)
    {
        int u = read(), v = read();
        addedge(u, v);
    }
    for(int i = 1; i <= n; i++) key[i] = in[i] == 1;
    BFS();
    topu();
    return printf("%lld", (sum % mod) * niyuan(n) % mod), 0;
}