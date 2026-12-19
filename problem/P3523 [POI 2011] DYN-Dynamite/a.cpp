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
#define mp(x, y) make_pair(x, y)

using ll = long long;
using pii = pair<int, int>;
using vi = vector<int>;
using vvi = vector<vi>;

const int INF = 0x3f3f3f3f;

int n, m;
vi d;
vvi e;

int cnt;
pii dfs(int u, int p, int dep, int lim)
{
    int lowu = d[u] ? dep : -INF, capu = INF;
    fif(v, e[u], v != p)
    {
        auto [lowv, capv] = dfs(v, u, dep + 1, lim);
        lowu = max(lowu, lowv), capu = min(capu, capv);
    }
    int btm = dep + dep - capu;

    if (btm >= lowu)
        lowu = -INF;
    
    if (dep + lim <= lowu)
        ++cnt, capu = dep - lim, lowu = -INF;
    
    btm = dep + dep - capu;
    if (u == 1 && btm < lowu)
        ++cnt;
    return mp(lowu, capu);
}

bool judge(int x)
{
    cnt = 0;
    dfs(1, 0, 0, x);
    return cnt <= m;
}

int main() {
	cin.tie(0)->sync_with_stdio(0);
	cin.exceptions(cin.failbit);

    cin >> n >> m;
    d.resize(n + 1), e.resize(n + 1);
    rep(i, 1, n + 1)
        cin >> d[i];
    rep(i, 0, n - 1)
    {
        int u, v;
        cin >> u >> v;
        e[u].push_back(v);
        e[v].push_back(u);
    }

    int l = 0, r = n / 2;
    while (l < r)
    {
        int mid = (l + r) / 2;
        if (judge(mid))
            r = mid;
        else
            l = mid + 1;
    }
    cout << l;
}