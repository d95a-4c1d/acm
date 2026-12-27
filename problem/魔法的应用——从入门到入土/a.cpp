#include <iostream>
#include <vector>

template <typename T>
using Vec = std::vector<T>;

using ll = long long;

void trans(ll &dst, const ll &src, bool cond)
{
    cond && (dst = std::max(dst, src));
}

int main(void)
{
    using std::cin, std::cout;
    cin.tie(nullptr)->sync_with_stdio(false);

    int n;
    cin >> n;
    Vec<ll> a(n + 1);
    for (int i = 1; i <= n; ++i)
        cin >> a[i];

    Vec<Vec<ll>> f(n + 1, Vec<ll>(n + 1));
    ll ans = 0;
    for (int len = n - 1; len >= 1; --len)
    {
        for (int l = 1, r; (r = l + len - 1) <= n; ++l)
        {
            ll i = n - len;
            trans(f[l][r], f[l - 1][r] + i * a[l - 1], l - 1 >= 1);
            trans(f[l][r], f[l][r + 1] + i * a[r + 1], r + 1 <= n);
            trans(ans, f[l][r] + a[l] * (i + 1), l == r);
        }
    }
    cout << ans << '\n';
}