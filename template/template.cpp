#include <iostream>
#include <vector>
#include <string>
#include <utility>
#include <algorithm>
using namespace std;

#define rep(i, begin, end) for (int i = (int)(begin), i##ed = (end); i < i##ed; ++i)
#define fin(i, v) for (auto &i : v)
#define fif(i, v, e) for (auto &i : v) if (e)
#define all(v) begin(v), end(v)
#define len(v) (int)(v).size()

using ll = long long;
using pii = pair<int, int>;
using vi = vector<int>;
using vvi = vector<vi>;

const int INF = 0x3f3f3f3f;

int main() {
	cin.tie(0)->sync_with_stdio(0);
	cin.exceptions(cin.failbit);
}

// 权值线段树
#include <climits>
struct sgt {
	vector<int> s;
    int n;
    int unit = 0;
	int f(int a, int b) { return a + b; }
	sgt(int n = 0, int def) : s(2*n, def), n(n) {}
    int &operator[](int i) {return s[i + n];}
	void upd(int i) {
		for (s[i += n]; i /= 2;)
			s[i] = f(s[i * 2], s[i * 2 + 1]);
	}
	int qry(int b, int e) {
		int ra = unit, rb = unit;
		for (b += n, e += n; b < e; b /= 2, e /= 2) {
			if (b % 2) ra = f(ra, s[b++]);
			if (e % 2) rb = f(s[--e], rb);
		}
		return f(ra, rb);
	}
};