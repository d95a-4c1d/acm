#include <cstdio>
#include <vector>

const int MAXN = 1e6 + 114;
typedef long long ll;

std::vector<int> e[MAXN];
int n;
ll f[MAXN], s[MAXN];
void addedge(int x, int y){ e[x].push_back(y); }
void dfs1(int u, int fa)
{
	for(auto v : e[u])
	{
		if(v == fa) continue;
		dfs1(v, u);
		s[u] += s[v];
		f[u] += f[v] + s[v];
	}
	s[u]++;
}

void dfs2(int u, int fa)
{
	for(auto v : e[u])
	{
		if(v == fa) continue;
		f[v] = f[u] - s[v] + n - s[v];
		dfs2(v, u);
	}
}

int main(void)
{
	scanf("%d", &n);
	for(int i = 2; i <= n; i++)
	{
		int u, v; scanf("%d%d", &u, &v);
		addedge(u, v);
		addedge(v, u);
	}

	dfs1(1, 1);
	dfs2(1, 1);

	int ans = 0;
	ll max = 0;
	for(int i = 1; i <= n; i++)
	{
		if(f[i] > max)
		{
			ans = i;
			max = f[i];
		}
	}

	printf("%d\n", ans);
	//printf("%d\n", f[42]);
	return 0;
}