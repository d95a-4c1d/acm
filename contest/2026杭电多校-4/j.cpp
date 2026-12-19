#include <iostream>
#include <vector>
#define int long long
using namespace std;

const int P = 998244353;

struct re
{
    signed l, r;

    static constexpr re empty = re{-1, -1};

    friend const re operator ^ (const re &lhs, const re &rhs)
    {
        return !(lhs.r < rhs.l || rhs.r < lhs.l);
    }

    friend const re operator & (const re &lhs, const re &rhs)
    {
        if (!(lhs ^ rhs))
            return re{-1, -1};

        return re{max(lhs.l, rhs.l), min(lhs.r, rhs.r)};
    }

    friend const re operator | (const re &lhs, const re &rhs)
    {
        if (!(lhs ^ rhs))
            return re{-1, -1};

        return re{min(lhs.l, rhs.l), max(lhs.r, rhs.r)};
    }

    friend const bool operator < (const re &lhs, const re &rhs)
    {
        if (lhs.l != rhs.l)
            return lhs.l < rhs.l;
        return lhs.r < rhs.r;
    }
};

void make_cross(vector<re> &v)
{
    sort(v.begin(), v.end());

    
}

void make_union(vector<re> &v)
{
    ;
}

void solve(void)
{
    int n;
    cin >> n;

    if (n % 4 != 0)
        return cout << 0 << '\n', void();
}

signed main(void)
{
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    int T;
    cin >> T;
    while (T--)
        solve();
}