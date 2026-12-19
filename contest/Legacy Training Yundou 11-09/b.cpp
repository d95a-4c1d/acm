#include <assert.h>
#include <iostream>
#include <vector>
#include <algorithm>
#include <functional>
using namespace std;

struct graph
{
    int n;
    vector<vector<int>> e;
    vector<bool> vis;
    vector<int> in, out;
    void add(int u, int v)
    {
        if(u == v) return;
        e[u].push_back(v);
        ++in[v], ++out[u];
    }
    bool available(void)
    {
        for(int i = 0; i < n; ++i)
            if(in[i] != out[i]) return false;
        return true;
    }
    graph(int _n) : n(_n), e(_n), vis(_n), in(_n), out(_n) {}
};

int edgcnt(graph &g, int s)
{
    if(g.vis[s]) return -1;
    int cnt = 0;
    function<void(int)> dfs = [&](int u)
    {
        g.vis[u] = true, cnt += g.e[u].size();
        for(const int &v : g.e[u])
            if(!g.vis[v]) dfs(v);
    };
    dfs(s);
    if(cnt == 0) return -1;
    return cnt;
}

bool check(const vector<int> &a, const vector<int> &b)
{
    vector<int> tb = a;
    sort(tb.begin(), tb.end());
    for(const int &i : b) if(!binary_search(tb.begin(), tb.end(), i)) return false;
    tb = b;
    sort(tb.begin(), tb.end());
    for(const int &i : a) if(!binary_search(tb.begin(), tb.end(), i)) return false;
    return true;
}

int main(void)
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr), cout.tie(nullptr);
    int n;
    cin >> n;
    vector<int> a(n), b(n);
    for(int &i : a) cin >> i;
    for(int &i : b) cin >> i;
    vector<int> tb = a;
    sort(tb.begin(), tb.end());
    tb.erase(unique(tb.begin(), tb.end()), tb.end());
    // for(const int &i : b)
    //     if(!binary_search(tb.begin(), tb.end(), i))
    //         return cout << -1, 0;
    for(int &i : a)
        i = lower_bound(tb.begin(), tb.end(), i) - tb.begin();
    for(int &i : b)
        i = lower_bound(tb.begin(), tb.end(), i) - tb.begin();
    graph g(tb.size());
    for(int i = 0; i < n; ++i) g.add(b[i], a[i]);
    if(!g.available()) return cout << -1 << endl, 0;
    int ans = 0;
    for(int i = 0; i < (int)tb.size(); ++i)
        ans += edgcnt(g, i) + 1;
    return cout << ans << endl, 0;
}