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

const int MAXN = 1e5 + 5;
bool locked[MAXN], lockback[MAXN];
int key[MAXN];
int n, m, p;

bool solve(int S, int T)
{
	int l = S, r = S;
	while(l != T && r != T)
	{
		locked[key[l]] = false;
		locked[key[r]] = false;
		if(locked[l-1] && locked[r]) return false;
		if(!locked[l - 1] && l > 1) --l;
		if(!locked[r] && r < n) ++r;
	}
	return true;
}

int main(void)
{
	freopen("game.in", "r", stdin);
	freopen("game.out", "w", stdout);
	n = rd(), m = rd(), p = rd();
	rep(i, 1, m)
	{
		int x = rd(), y = rd();
		key[y] = x, locked[x] = lockback[x] = true;
	}
	rep(i, 1, p)
	{
		rep(i, 1, n) locked[i] = lockback[i];
		int S = rd(), T = rd();
		bool ans = solve(S, T);
		if(ans) printf("YES\n");
		else printf("NO\n");
	}
	return 0;
}