#include <cstdio>
#include <cctype>
#include <utility>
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

const int MAXN = 1e3 + 5;
const int p = 1e9 + 7;

int mat[MAXN][MAXN], c[MAXN][MAXN], N;

void pre(int k, bool flag) // 
{
	int mask = 1 << k;
	rep(i, 1, N) drep(j, N, 1)
		c[i][j] = (c[i][j+1] + 1) * (((mat[i][j] & mask) >> k) ^ flag ^ 1);
}

ll n(ll x){return x < 0 ? x + p : x;}

pair<int, int> stk[MAXN], *top;
ll solve(int k, bool flag)
{
	pre(k, flag);
	ll ans = 0;
	rep(j, 1, N)
	{
		top = stk;
		*top = {0, N + 1};
		ll flow = 0;
		drep(i, N, 1)
		{
			int curr = c[i][j];
			while(top > stk && top->first > curr)
				flow = n(flow - 1ll * top->first * ((top-1)->second - top->second) % p), --top;
			flow = (1ll * (top->second - i) * curr % p + flow) % p;
			ans = (flow + ans) % p;
			*++top = {curr, i};
		}
	}
	return ans;
}

ll _2pow(int k)
{
	ll ans = 1;
	while(k--) ans <<= 1, ans %= p;
	return ans;
}

int main(void)
{
	freopen("sum.in", "r", stdin);
	freopen("sum.out", "w", stdout);
	N = rd();
	rep(i, 1, N) rep(j, 1, N) mat[i][j] = rd();

	ll g_ansor = 0, g_ansand = 0;
	rep(k, 0, 30)
	{
		ll ansand = 0, ansor = (1ll * N * (N + 1) / 2) % p;
		ansor = ansor * ansor % p;
		ansand = solve(k, 1);
		ansor = n(ansor - solve(k, 0));
		g_ansor = (g_ansor + ansor * _2pow(k) % p) % p;
		g_ansand = (g_ansand + ansand * _2pow(k) % p) % p;
	}
	return printf("%lld %lld", g_ansand, g_ansor), 0;
}