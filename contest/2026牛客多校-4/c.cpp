#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

using ll = long long;

struct TestCase
{
    using S = TestCase;

    vector<bool> s;
    vector<int> d;

    struct cmp
    {
        const vector<bool> &wa;

        ll calc(const S &lhs, const S &rhs)
        {
            ll ans = 0;
            vector<bool> nwa = wa;
            for (int i = 1; i < wa.size(); ++i)
            {
                if (!wa[i])
                    ans += lhs.d[i];
                nwa[i] = nwa[i] | lhs.s[i];
            }
            for (int i = 1; i < wa.size(); ++i)
            {
                if (!nwa[i])
                    ans += rhs.d[i];
            }
            return ans;
        }

        bool operator()(const S &lhs, const S &rhs)
        {
            return calc(lhs, rhs) < calc(rhs, lhs);
        }

        cmp(const vector<bool> &wa) : wa(wa) {}
    };
};


int main(void)
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        vector<bool> s;
        
        for (int j = 1; j <= m; ++j)
        {
            ;
        }
    }
}