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

int n, g, k, a, b;
const ll INF = 0x3f3f3f3f;
ll ans;
vi m;
vvi e;

void dfs(int u, int p, ll l, ll r)
{
    if (len(e[u]) == 1)
        ans += (lower_bound(all(m), r) - lower_bound(all(m), l)) * k;

    fif(v, e[u], v != p)
    {
        int d = max(1, len(e[v]) - 1);
        dfs(v, u, min(INF, l * d), min(INF, r * d));
    }
}


int main() {
	cin.tie(0)->sync_with_stdio(0);
	cin.exceptions(cin.failbit);

    cin >> n >> g >> k;
    m.resize(g), e.resize(n + 1);

    fin(i, m)
        cin >> i;
    cin >> a >> b;
    e[a].push_back(b);
    e[b].push_back(a);
    rep(i, 0, n - 2)
    {
        int u, v;
        cin >> u >> v;
        e[u].push_back(v);
        e[v].push_back(u);
    }

    sort(all(m));
    int d = max(1, len(e[a]) - 1);
    dfs(a, b, k * d, (k + 1) * d);
    d = max(1, len(e[b]) - 1);
    dfs(b, a, k * d, (k + 1) * d);
    cout << ans;
}