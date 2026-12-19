#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// namespace FR
// {
// 	const int SIZE = 1 << 20;
// 	char buf[SIZE], *p1 = buf, *p2 = buf;
// 	#define gc() (p1==p2&&(p2=(p1=buf)+fread(buf,1,SIZE,stdin),p1==p2)?EOF:*p1++)
// 	template<typename T>
// 	void rd(T &x)
// 	{
// 		x = 0;
// 		int ch = gc();
// 		while(!isdigit(ch)) ch = gc();
// 		while(isdigit(ch)) x = 10 * x + ch - '0', ch = gc();
// 	}
// } using FR::rd;

template<typename T>
void rd(T &x){cin >> x;}

vector<vector<int>> son;
vector<int> load;

int n, m, k, ans;
void dfs(int u)
{
	for (int v : son[u]) dfs(v);
	sort(son[u].begin(), son[u].end(),
		[](const int a, const int b) {
			return load[a] < load[b];
	});
	for (int v : son[u])
		if(load[u] + load[v] - 1<= m)
			load[u] += load[v] - 1, ++ans;
		else break;
}

int main(void)
{
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	rd(n), rd(m);
	son.resize(n), load.resize(n);
	for (int i = 0; i < n; ++i) rd(load[i]);
	for (int i = 0; i < n; ++i) {
		rd(k), son[i].resize(k), load[i] += k;
		for(int &j : son[i]) rd(j);
	}
	return printf("%d\n", (dfs(0), ans)), 0;
}
