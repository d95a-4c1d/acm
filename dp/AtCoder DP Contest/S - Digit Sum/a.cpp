#include <iostream>
#include <string>
#include <cstring>
using namespace std;

#define sz(x) (int)x.size()

const int P = 1e9 + 7;
int ping[100], pong[100], b[10005], sum[10005];

void solve(void)
{
	string s;
	int D;
	cin >> s >> D;
	for (int i = 0; i < sz(s); ++i)
	{
		b[i + 1] = s[i] - '0';
		sum[i + 1] = (sum[i] + b[i + 1]) % D;
	}
	int *f = ping, *f_ = pong;
	int ans = (sum[sz(s)] == 0);
	memset(f, 0, D * sizeof(int));
	f[0] = 1;
	for (int i = sz(s); i >= 1; --i)
	{
		memset(f_, 0, D * sizeof(int));
		for (int k = 0; k < b[i]; ++k)
			ans = (ans + f[(2 * D - k % D - sum[i - 1]) % D]) % P;
		for (int j = 0; j < D; ++j)
			for (int k = 0; k <= 9; ++k)
                f_[j] = (f_[j] + f[(2 * D - k % D + j) % D]) % P;
		swap(f, f_);
	}
	cout << (ans - 1 + P) % P << '\n';
}

int main(void)
{
	solve();
}