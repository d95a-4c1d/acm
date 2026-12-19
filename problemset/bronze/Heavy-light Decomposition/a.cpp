#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

template <typename T>
using V = vector<T>;

template <typename T1, typename T2>
using P = pair<T1, T2>;

using ll = long long;

#define sz(x) (int)x.size()

struct Chain
{
    int fa, l, r;
    int len() const
    {
        return r - l + 1;
    }
};

struct Tree
{
    int N;
    int root = 0;
    V<int> fa = V<int>(N);
    V<V<int>> son = V<V<int>>(N);
    void link(int p, int u)
    {
        son[p].push_back(u);
        fa[u] = p;
    }
    friend ostream &operator<<(ostream &os, const Tree &t)
    {
        for (int i = 1; i < t.N; ++i)
            cout << t.fa[i] << ' ';
        return os;
    }
};

Tree make_tree(int N, const V<Chain> &cs)
{
    Tree t{N};
    for (auto [fa, l, r] : cs)
    {
        if (fa)
            t.link(fa, l);
        else if (!t.root)
            t.root = l;
        for (int i = l; i + 1 <= r; ++i)
            t.link(i, i + 1);
    }
    return t;
}

V<int> make_heavy(int N, const V<Chain> &cs)
{
    V<int> heavy(N);
    for (auto [fa, l, r] : cs)
        for (int i = l; i + 1 <= r; ++i)
            heavy[i] = i + 1;
    return heavy;
}

V<int> calc_siz(const Tree &t)
{
    struct
    {
        const Tree &t;
        V<int> siz = V<int>(t.N, 1);
        void dfs(int u)
        {
            for (int v : t.son[u])
                dfs(v), siz[u] += siz[v];
        }
    } dfs{t};
    dfs.dfs(t.root);
    return dfs.siz;
}

bool check(const Tree &t, const V<Chain> &cs)
{
    auto heavy = make_heavy(t.N, cs);
    auto siz = calc_siz(t);
    for (int i = 1; i < t.N; ++i)
    {
        if (!heavy[i] && !t.son[i].empty())
            return false;
        for (int v : t.son[i])
            if (siz[v] > siz[heavy[i]])
                return false;
    }
            
    return true;
}

V<Chain> read_k_chain(int k)
{
    V<Chain> cs(k);
    for (auto &[fa, l, r] : cs)
        cin >> l >> r, fa = 0;
    return cs;
}

struct cmplen
{
    bool operator()(const Chain &a, const Chain &b)
    {
        return a.len() < b.len();
    }
};

void dispatch(V<Chain> &cs)
{
    auto it = max_element(cs.begin(), cs.end(), cmplen{});
    iter_swap(cs.begin(), it);
    int top = cs[0].l, btm = cs[0].r;
    for (int i = 1; i < sz(cs); ++i)
        cs[i].fa = max(top, btm - cs[i].len());
}

void solve()
{
    int n, k;
    cin >> n >> k;
    auto cs = read_k_chain(k);
    dispatch(cs);
    auto t = make_tree(n + 1, cs);
    if (check(t, cs))
        cout << t << '\n';
    else
        cout << "IMPOSSIBLE\n";
}

int main(void)
{
    int T;
    cin >> T;
    while (T--)
        solve();
}