#include <iostream>
#include <vector>
#include <algorithm>
#include <utility>
using namespace std;
using ll = long long;

struct re
{
    int x, d;
    ll A;

    bool cover(const re &rhs)
    {
        return d - (rhs.x - x) >= rhs.d;
    }
};

int main(void)
{
    int n;
    cin >> n;
    vector<int> d(n + 1);
    for (int i = 1; i <= n; ++i)
    {
        cin >> d[i];
    }

    ll ans = 0;
    vector<re> stk;
    vector<ll> answers(n + 1);
    for (int i = n; i >= 1; --i)
    {
        re curr{i, d[i], 0};
        while (!stk.empty() && curr.cover(stk.back()))
        {
            ans -= stk.back().A;
            stk.pop_back();
        }
        ll h = stk.empty() ? curr.d : stk.back().x - curr.x;
        ans += curr.A = (curr.d + curr.d - h) * h; // 不除以2，因为答案要两倍
        stk.push_back(curr);
        answers[i] = ans;
    }
    for (int i = 1; i <= n; ++i)
    {
        cout << answers[i] << '\n';
    }
}