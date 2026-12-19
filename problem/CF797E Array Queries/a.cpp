#include <iostream>
#include <vector>
#include <cmath>
using namespace std;

struct Solution
{
    int n;
    int sqrtn;
    vector<int> a;
    vector<vector<int>> f;

    Solution(int n, vector<int> a)
        : n(n), sqrtn(sqrt(n) + 1), a(a), f(n + 1, vector<int>(sqrtn))
    {
        for (int k = 1; k < sqrtn; ++k)
            for (int p = n; p >= 1; --p)
                f[p][k] = p + a[p] + k > n ? 1 : f[p + a[p] + k][k] + 1;
    }

    int route(int p, int k)
    {
        if (k < sqrtn)
            return f[p][k];

        int ans = 0;
        for (; p <= n; p = p + a[p] + k)
            ++ans;
        return ans;
    }
};

int main(void)
{
    int n;
    cin >> n;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; ++i)
        cin >> a[i];

    Solution s(n, a);

    int q;
    cin >> q;
    for (int i = 0; i < q; ++i)
    {
        int p, k;
        cin >> p >> k;
        cout << s.route(p, k) << '\n';
    }
}
