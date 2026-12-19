#include <cstdio>
#include <list>

const int MAXN = 1e6+5;
const int MAXM = 1e6+5;

struct mlist
{
    static mlist pool[MAXN];
    static int cnt;
    int v;
    mlist *nxt;
    void operator ++ (void) {*this = *nxt;}
    void push_front(int x){pool[++cnt].nxt = this;*this = pool[cnt];}
    mlist *begin(void){return this;}
    mlist *end(void){return nullptr;}
};

mlist e[MAXN];
// int head[MAXN], nxt[2*MAXM], to[2*MAXM], cnt;
void add(int u, int v){e[u].push_front(v);}

int sz[MAXN], bac[MAXN];
void dfs(int u, int fa)
{
	sz[u] = 1;
	for(int v : e[u]) if(v != fa)
        dfs(v, u), sz[u] += sz[v];
	++bac[sz[u]];
}

int main(void)
{
	int n;
	scanf("%d", &n);
	for(int i = 2; i <= n; ++i)
	{
		int u, v;
		scanf("%d%d", &u, &v);
		add(u, v), add(v, u);
	}
	dfs(1, 1);
	int ans = 0;
	for(int i = 1; i <= sz[1]; ++i) if(sz[1] % i == 0)
	{
		int t = 0;
		for(int j = i; j <= sz[1]; j += i) t += bac[j];
		if(t * i == sz[1]) ++ans;
	}
	return printf("%d\n", ans), 0;
}