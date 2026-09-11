// I. DAG Query - QOJ 14322
// https://qoj.ac/contest/2524/problem/14322
// Interactive: flush output after every query and answer.

#include <algorithm>
#include <iostream>
#include <string>
#include <utility>
#include <vector>
using namespace std;

#define rep(i, begin, end) for (int i = (int)(begin), i##ed = (int)(end); i < i##ed; ++i)
#define all(v) (v).begin(), (v).end()
#define len(v) (int)(v).size()

using ll = long long;
using pii = pair<int, int>;
using vi = vector<int>;
using vvi = vector<vi>;

const int INF = 0x3f3f3f3f;
const ll LINF = 0x3f3f3f3f3f3f3f3fLL;

const ll P = 998244353;

ll power(ll a, ll b)
{
    ll res = 1;
    for (; b; b >>= 1, a = a * a % P)
        if (b & 1)
            res = res * a % P;
    return res;
}

void solve(void)
{
    int n, m;
    cin >> n >> m;
    rep(i, 0, m)
    {
        int u, v;
        cin >> u >> v;
    }

    // g has degree at most n - 1; for n > 1, g(0) = 0.
    vector<ll> y(n);
    rep(i, n == 1 ? 0 : 1, n)
    {
        cout << "? 1 " << n << ' ' << i << endl;
        if (!(cin >> y[i]) || y[i] == -1)
            return;
    }

    cout << "!" << endl;
    ll k;
    if (!(cin >> k) || k == -1)
        return;
    if (k < n)
    {
        cout << y[k] << endl;
        return;
    }

    // Lagrange interpolation at consecutive points 0, ..., n - 1.
    vector<ll> fact(n, 1), invfact(n, 1);
    rep(i, 1, n)
        fact[i] = fact[i - 1] * i % P;
    invfact[n - 1] = power(fact[n - 1], P - 2);
    for (int i = n - 1; i > 0; --i)
        invfact[i - 1] = invfact[i] * i % P;

    vector<ll> pre(n + 1, 1), suf(n + 1, 1);
    rep(i, 0, n)
        pre[i + 1] = pre[i] * (k - i + P) % P;
    for (int i = n - 1; i >= 0; --i)
        suf[i] = suf[i + 1] * (k - i + P) % P;

    ll ans = 0;
    rep(i, 0, n)
    {
        ll term = y[i] * pre[i] % P * suf[i + 1] % P;
        term = term * invfact[i] % P * invfact[n - 1 - i] % P;
        if ((n - 1 - i) & 1)
            ans = (ans - term + P) % P;
        else
            ans = (ans + term) % P;
    }
    cout << ans << endl;
}

int main(void)
{
    cin.tie(nullptr)->sync_with_stdio(false);

    int T = 1;
    // cin >> T;
    while (T--)
        solve();
    return 0;
}
