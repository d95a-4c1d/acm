#include <vector>
#include <stack>
#include <iostream>
#include <numeric>
using namespace std;

#define all(x) x.begin(), x.end()
#define sz(x) (int)x.size()

template <typename T>
using V = vector<T>;

template <typename T1, typename T2>
using P = pair<T1, T2>;

struct DSU
{
    V<int> fa;
    DSU(int N) : fa(N) { iota(all(fa), 0); }
    int top(int x) { return fa[x] = fa[x] == x ? x : top(fa[x]); }
    bool same(int x, int y) { return top(x) == top(y); }
    void merge(int x, int y) { fa[top(y)] = top(x); }
};

V<char> solve(int n, const V<int> &a)
{
    // block_id, pos
    V<char> ans(sz(a));
    DSU dsu(n + 1);
    stack<P<int, int>> stk;
    for (int i = 0; i < sz(a); ++i)
    {
        if (i != sz(a) - 1 && (stk.empty() || dsu.same(stk.top().first, a[i])))
        {
            stk.push({dsu.top(a[i]), i});
            continue;
        }

        auto [id, pos] = stk.top();
        stk.pop();
        ans[pos] = '(', ans[i] = ')';
        dsu.merge(id, a[i]);
    }
    return ans;
}

int main(void)
{
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    int T;
    cin >> T;
    while (T--)
    {
        int n;
        cin >> n;
        V<int> a(2 * n);
        for (int i = 0; i < sz(a); ++i)
            cin >> a[i];
        auto ans = solve(n, a);
        for (int i = 0; i < sz(ans); ++i)
            cout << ans[i];
        cout << '\n';
    }
}