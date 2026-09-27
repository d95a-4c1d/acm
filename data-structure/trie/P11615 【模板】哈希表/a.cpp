#include <iostream>
#include <vector>
#include <array>
#include <map>
#include <cstring>
#include <unordered_map>
#include <algorithm>
#include <chrono>
using namespace std;

using ull = unsigned long long;
const ull SIZE = 1 << 24;
const ull MASK = SIZE - 1;

int head[SIZE], cnt;
struct Node
{
	ull k, v;
	int nxt;
} ns[5000000];

ull hash_key(ull x)
{
	static const ull seed = chrono::steady_clock::now().time_since_epoch().count();
	x += seed + 0x9e3779b97f4a7c15ULL;
	x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
	x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
	return x ^ (x >> 31);
}

ull qry(ull k, ull v)
{
	ull ans = 0;
	ull u = hash_key(k) & MASK;
	for (int i = head[u]; ~i; i = ns[i].nxt)
	{
		if (ns[i].k == k)
		{
			ans = ns[i].v;
			ns[i].v = v;
			return ans;
		}
	}
	ns[cnt] = {k, v, head[u]};
	head[u] = cnt++;
	return 0;
}

int main(void)
{
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	memset(head, -1, sizeof(head));
	ull n;
	cin >> n;
	ull ans = 0;
	for (ull i = 1; i <= n; ++i)
	{
		ull x, y;
		cin >> x >> y;
		ans += i * qry(x, y);
	}
	cout << ans << '\n';
}
