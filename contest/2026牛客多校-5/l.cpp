#include <iostream>
#include <vector>
#include <cstring>
#include <queue>
#define sz(x) ((int)x.size())
#define rep(i, be, ed) for (int i = be, i##e = ed; i < i##e; ++i)
using namespace std;
using ll = long long;
using vi = vector<int>;
const ll INF = 0x3f3f3f3f3f3f3f3f;

struct PushRelabel
{
    struct Edge
    {
        int dest, back;
        ll f, c;
    };
    vector<vector<Edge>> g;
    vector<ll> ec;
    vector<Edge *> cur;
    vector<vi> hs;
    vi H;
    PushRelabel(int n) : g(n), ec(n), cur(n), hs(2 * n), H(n) {}
    void addEdge(int s, int t, ll cap, ll rcap = 0)
    {
        if (s == t)
            return;
        g[s].push_back({t, sz(g[t]), 0, cap});
        g[t].push_back({s, sz(g[s]) - 1, 0, rcap});
    }
    void addFlow(Edge &e, ll f)
    {
        Edge &back = g[e.dest][e.back];
        if (!ec[e.dest] && f)
            hs[H[e.dest]].push_back(e.dest);
        e.f += f;
        e.c -= f;
        ec[e.dest] += f;
        back.f -= f;
        back.c += f;
        ec[back.dest] -= f;
    }
    ll calc(int s, int t)
    {
        int v = sz(g);
        H[s] = v;
        ec[t] = 1;
        vi co(2 * v);
        co[0] = v - 1;
        rep(i, 0, v) cur[i] = g[i].data();
        for (Edge &e : g[s])
            addFlow(e, e.c);
        for (int hi = 0;;)
        {
            while (hs[hi].empty())
                if (!hi--)
                    return -ec[s];
            int u = hs[hi].back();
            hs[hi].pop_back();
            while (ec[u] > 0) // discharge u
                if (cur[u] == g[u].data() + sz(g[u]))
                {
                    H[u] = 1e9;
                    for (Edge &e : g[u])
                        if (e.c && H[u] > H[e.dest] + 1)
                            H[u] = H[e.dest] + 1, cur[u] = &e;
                    if (++co[H[u]], !--co[hi] && hi < v)
                        rep(i, 0, v) if (hi < H[i] && H[i] < v)-- co[H[i]], H[i] = v + 1;
                    hi = H[u];
                }
                else if (cur[u]->c && H[u] == H[cur[u]->dest] + 1)
                    addFlow(*cur[u], min(ec[u], cur[u]->c));
                else
                    ++cur[u];
        }
    }
    bool leftOfMinCut(int a) { return H[a] >= sz(g); }
};

class Solution
{
    int n, m;

    void answer(ll ans) { cout << ans << '\n'; }
    void fail(void) { answer(-1); }
    int ver(int i, int j) { return (i - 1) * m + j; }
    int up(int i, int j) { return 2 * ver(i, j) - 1; }
    int down(int i, int j) { return 2 * ver(i, j); }

public:
    void solve()
    {
        cin >> n >> m;

        ll sum = 0;
        bool same = true;
        vector<vector<int>> a(n + 1, vector<int>(m + 1));
        for (int i = 1; i <= n; ++i)
            for (int j = 1; j <= m; ++j)
                cin >> a[i][j], sum += a[i][j], same = same && a[i][j] == a[1][1];

        if (n == 1 || m == 1)
            return answer(same ? 0 : -1);

        ll child = sum - 1ll * (n + m - 1) * a[1][1];
        ll mother = 1ll * n * m - (n + m - 1);
        if (child % mother != 0)
            return answer(-1);
        ll target = child / mother, total = target - a[1][1];

#if 0
        PushRelabel pr(2 * n * m + 1);
        for (int i = 1; i <= n; ++i)
            for (int j = 1; j <= m; ++j)
            {
                pr.addEdge(up(i, j), down(i, j), target - a[i][j]);
                if (i != 1)
                    pr.addEdge(down(i - 1, j), up(i, j), INF);
                if (j != 1)
                    pr.addEdge(down(i, j - 1), up(i, j), INF);
            }

        ll maxflow = pr.calc(up(1, 1), down(n, m));
        answer(maxflow == total ? total : -1);
#endif

#if 1
        vector<vector<ll>> b(n + 1, vector<ll>(m + 1));
        for (int i = 1; i <= n; ++i)
            for (int j = 1; j <= m; ++j)
                b[i][j] = target - a[i][j];

        for (int i = 1; i <= n; ++i)
            for (int j = 1; j <= m; ++j)
            {
                ll need = b[i][j];
                if (i != 1)
                    need -= b[i - 1][j];
                if (need < 0)
                    return fail();

                if (j != 1)
                    b[i][j - 1] -= need;
                if (b[i][j - 1] < 0)
                    return fail();
            }

        for (int j = 1; j < m; ++j)
            if (b[n][j] != 0)
                return fail();

        if (b[n][m] != total)
            return fail();

        answer(total);
#endif
    }
};

int main(void)
{
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    int T;
    cin >> T;
    while (T--)
    {
        Solution s;
        s.solve();
    }

}


