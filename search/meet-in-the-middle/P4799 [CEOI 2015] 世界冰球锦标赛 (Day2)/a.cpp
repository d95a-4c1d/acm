#include <cassert>
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
using ll = long long;

vector<ll> gen(const vector<ll> &a)
{
    // assert(a.size() < 30);
    vector<ll> res;
    int n = a.size();
    res.reserve(1 << n);
    for (int s = 0; s < 1 << n; ++s)
    {
        ll sum = 0;
        for (int i = 0; i < n; ++i)
            if ((s >> i) & 1)
                sum += a[i];
        res.push_back(sum);
    }
    return res;
}

int main(void)
{
    int N;
    ll M;
    cin >> N >> M;
    vector<ll> a(N / 2), b(N - N / 2);
    for (auto &it : a) cin >> it;
    for (auto &it : b) cin >> it;

    auto u = gen(a), v = gen(b);

    sort(u.begin(), u.end());
    sort(v.begin(), v.end());

    ll ans = 0;
    for (auto it : v)
        ans += upper_bound(u.begin(), u.end(), M - it) - u.begin();
    cout << ans << endl;
}