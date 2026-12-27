#include <iostream>
#include <algorithm>
#include <map>
#include <vector>

using ll = long long;

struct num
{
    int base, exp;
    void maintain(void)
    {
        while ((base & 1) == 0)
            base >>= 1, ++exp;
    }
    num next(void) const
    {
        num res = *this;
        ++res.base, res.maintain();
        return res;
    }
    friend bool operator<(const num &lhs, const num &rhs)
    {
        int lbit = std::__lg(lhs.base);
        int rbit = std::__lg(rhs.base);
        int llen = lbit + lhs.exp;
        int rlen = rbit + rhs.exp;
        if (llen != rlen)
            return llen < rlen;
        return ((ll)lhs.base << (30 - lbit)) < ((ll)rhs.base << (30 - rbit));         
    }
    num(int b, int e = 0) : base(b), exp(e) { maintain(); }
};

int main(void)
{
    using std::cin, std::cout;
    cin.tie(nullptr)->sync_with_stdio(false);

    int T;
    cin >> T;
    while (T--)
    {
        int n;
        cin >> n;
        std::map<num, ll> c;
        for (int i = 1; i <= n; ++i)
        {
            int ai;
            cin >> ai;
            ++c[ai];
        }

        ll ans = 0;
        for (auto it = c.begin(); it != c.end(); ++it)
        {
            auto &[k, v] = *it;
            if (v > 1)
            {
                ans += v - 1;
                c[k.next()] += v - 1;
            }
        }

        cout << ans << '\n';
    }
}