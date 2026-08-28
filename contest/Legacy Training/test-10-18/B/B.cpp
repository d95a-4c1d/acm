#include <cstdio>
#include <cctype>
#include <algorithm>
#include <vector>
#define rep(i, l, r) for(int i = l, i##e = r; i <= i##e; ++i)
#define drep(i, r, l) for(int i = r, i##e = l; i >= i##e; --i)
using namespace std;
typedef long long ll;

namespace FR
{
    #define gc() (p1==p2&&(p2=(p1=buf)+fread(buf,1,SIZE,stdin),p1==p2)?EOF:*p1++)
    const int SIZE = 1 << 20;
    char buf[SIZE], *p1 = buf, *p2 = buf;
    int rd(void)
    {
        int x = 0;
        char ch = gc();
        while(!isdigit(ch)) ch = gc();
        while(isdigit(ch)) x = 10 * x + ch - '0', ch = gc();
        return x;
    }
} using FR::rd;

const int MAXN = 1e6 + 5;
int head[MAXN], nxt[MAXN], to[MAXN];
void add(int u, int v)
{
	static int cnt;
	nxt[++cnt] = head[u];
	head[u] = cnt;
	to[cnt] = v;
}

int longest[MAXN];
vector<int> son[MAXN];
int p[MAXN];

void dfs(int u, int fa)
{
	longest[u] = 0;
	p[u] = fa;
	for(int i = head[u]; i; i = nxt[i])
	{
		int v = to[i];
		if(v == fa) continue;
		son[u].push_back(v);
		dfs(v, u), longest[u] = max(longest[u], longest[v] + 1);
	}
	auto cmp = [](const int a, const int b) {
		return longest[a] < longest[b];
	};
	sort(son[u].begin(), son[u].end(), cmp);
}

int vis[MAXN];
int solve(int S, int T)
{
	int N = S, ans = 0;
	while(N != T)
	{
		vis[N] = 1;
		while(!son[N].empty())
		{
			son[N].pop_back(), ++ans;
			if(son[N].empty()) break;
			N = son[N].back();
		}
		N = p[N], son[N].pop_back();
		if(vis[N]) ++ans;
	}
	return ans;
}

int main(void)
{
	freopen("B.in", "r", stdin);
	freopen("B.out", "w", stdout);
	int n = rd(), T = rd(), S = rd();
	rep(i, 2, n)
	{
		int u = rd(), v = rd();
		add(u, v), add(v, u);
	}
	dfs(T, T);
	return printf("%d\n", solve(S, T)), 0;
}