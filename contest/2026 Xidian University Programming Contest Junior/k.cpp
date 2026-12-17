#include <iostream>
#include <vector>
#include <cassert>

template <typename T>
using V = std::vector<T>;

using ll = long long;
const ll P = 1e9 + 7;

ll qpow(ll x, ll k, ll r = 1)
{
    return k ? qpow(x * x % P, k >> 1, r * (k & 1 ? x : 1) % P) : r;
}

class Combine
{
    ll n;
    V<ll> fact, invfact;

public:
    Combine(ll n_) : n(n_), fact(n + 1), invfact(n + 1)
    {
        fact[0] = 1;
        for (ll i = 1; i <= n; ++i)
            fact[i] = fact[i - 1] * i % P;
        invfact[n] = qpow(fact[n], P - 2);
        for (ll i = n - 1; i >= 0; --i)
            invfact[i] = invfact[i + 1] * (i + 1) % P;
    }
    ll operator()(int n, int k)
    {
        assert(0 <= n && n <= this->n);
        if (k < 0 || k > n)
            return 0;
        return fact[n] * invfact[k] % P * invfact[n - k] % P;
    }

    void smoke(void)
    {
        assert(qpow(2, 10) == 1024);
        assert(fact[3] == 6);
        assert(invfact[1] == 1);
        assert((*this)(3, 2) == 3);
        assert((*this)(5, 2) == 10);
        assert((*this)(6, 3) == 20);
    }
};

int main(void)
{
    // Combine test(114);
    // test.smoke();

    using std::cin, std::cout;
    cin.tie(nullptr)->sync_with_stdio(false);
    int k, n = 0;
    cin >> k;
    V<ll> c(k + 1);
    for (int i = 1; i <= k; ++i)
        cin >> c[i], n += c[i];
    ll ans = 1, rest = n;
    Combine C(n);
    for (int i = k; i >= 1; --i)
    {
        ans = ans * C(rest - 1, c[i] - 1) % P;
        rest -= c[i];
    }
    cout << ans << '\n';
}