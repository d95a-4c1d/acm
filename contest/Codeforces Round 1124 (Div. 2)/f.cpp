#include <iostream>
#include <vector>
#include <utility>
using namespace std;

using ll = long long;
template <typename T>
using V = vector<T>;
template <typename U, typename V>
using P = pair<U, V>;

const int INF = 0x3f3f3f3f;

struct re
{
    int val = 0, siz = 0;
    ll dis = 0;
    const re flat(void) const
    {
        return {val, siz, 0};
    }
    ll merge(const re &rhs)
    {
        ll res = rhs.siz + rhs.dis;
        dis += res;
        siz += rhs.siz;
        return res;
    }
};

void solve(void)
{
    int n;
    cin >> n;
    V<re> stk(1, {INF, 0, 0});
    ll ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        int pi;
        cin >> pi;
        re pre{0, 0, 0};
        while (stk.back().val < pi)
        {
            auto it = stk.back();
            stk.pop_back();
            ans += it.merge(pre.flat());
            pre = it;
        }
        re cur{pi, 1, 0};
        ans += cur.merge(pre);
        stk.push_back(cur);
    }
    cout << ans << '\n';
}