#include <iostream>
#include <vector>
using namespace std;

template <typename T>
using V = vector<T>;

template <typename T1, typename T2>
using P = pair<T1, T2>;

V<V<int>> make_graph(int N, const V<P<int, int>> &es)
{
    V<V<int>> e(N);
    for (auto [u, v] : es)
    {
        e[u].push_back(v);
        e[v].push_back(u);
    }
    return e;
}

struct DFS
{
    int N;
    const V<V<int>> &e;
    DFS(int N_, const V<V<int>> &g) : N(N_), e(g) {}

    int ts;
    V<int> a;
    V<int> dfs(void)
    {
        ts = 0;
        a.resize(N);
        for (int i = 1; i < N; ++i)
            if (!a[i])
                dfs(i, 0);
        return a;
    }
    void dfs(int u, int p)
    {
        a[u] = ++ts;
        for (int v : e[u])
            if (v != p)
                dfs(v, u);
        ++ts;
    }
};

void solve1(void)
{
    int n, m;
    cin >> n >> m;
    V<P<int, int>> es(m);
    for (auto &[u, v] : es)
        cin >> u >> v;
    auto g = make_graph(n + 1, es);
    DFS dfs(n + 1, g);
    auto a = dfs.dfs();
    for (int i = 1; i <= n; ++i)
        cout << a[i] << ' ';
    cout << '\n';
}

void solve2(void)
{                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            
    int n;
    cin >> n;
    V<int> bac(2 * n + 1);
    for (int i = 1; i <= n; ++i)
    {
        int bi;
        cin >> bi;
        bac[bi] = i;
    }
    V<int> stk = {0};
    V<P<int, int>> ans;
    for (int i = 1; i <= 2 * n; ++i)
    {
        if (!bac[i])
        {
            stk.pop_back();
            continue;
        }
        if (stk.back() != 0)
            ans.push_back({bac[i], stk.back()}); // 补题 AC
        stk.push_back(bac[i]);                   //
    }
    cout << ans.size() << '\n';
    for (auto [u, v] : ans)
        cout << u << ' ' << v << '\n';
}

int main(void)
{
    string tag;
    cin >> tag;
    int T;
    cin >> T;
    while (T--)
    {
        if (tag[0] == 'c')
            solve1();
        else
            solve2();
    }
}