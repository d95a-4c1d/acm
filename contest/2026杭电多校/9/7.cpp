#include <iostream>
#include <algorithm>
#include <vector>
#include <random>
#define int long long
using namespace std;
const int mod = 998244853;
const int base = 1e9 + 7;

struct Trr
{
    vector<int> c;

    Trr(int n) : c(n + 1) {}

    int lowbit(int i)
    {
        return i & (-i);
    }

    void add(int p, int v)
    {
        for (int i = p; i < c.size(); i += lowbit(i))
        {
            c[i] = (c[i] + v) % mod;
        }
    }

    int sum(int p)
    {
        int ans = 0;
        for (int i = p; i > 0; i -= lowbit(i))
        {
            ans = (ans + c[i]) % mod;
        }
        return ans;
    }
};

int qpow(int x, int k)
{
    int res = 1, tmp = x;
    while (k)
    {
        if (k & 1)
            res = res * tmp % mod;
        k >>= 1, tmp = tmp * tmp % mod;
    }
    return res;
}

struct Encoder
{
    mt19937 engine;
    uniform_int_distribution<int> dist;
    vector<int> rnd;
    Encoder(int n) : rnd(n + 1), engine(random_device{}()), dist(1, mod - 1)
    {
        long long sum = 0;
        for (int i = 0; i < n - 1; ++i)
        { // n == k
            rnd[i] = dist(engine);
            sum = (sum + rnd[i]) % mod;
        }
        rnd[n - 1] = (mod - sum) % mod; // 使所有 rnd[0..n-1] 的和 ≡ 0
        rnd[n] = 0;                     // 未使用
    }

    int encode(int a, int c, bool flag = 0)
    {
        if (flag)
            return (mod - qpow(base, a) * rnd[c] % mod) % mod;
        return qpow(base, a) * rnd[c] % mod;
    }
};

void solve(void)
{
    int n, q, k;
    cin >> n >> q >> k;
    vector<int> a(n + 1), c(n + 1);
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
        cin >> c[i];
    Trr trr(n + 1);
    Encoder enc(k);
    for (int i = 1; i <= n; ++i)
        trr.add(i, enc.encode(a[i], c[i]));

    for (int i = 1; i <= q; ++i)
    {
        int op;
        cin >> op;
        if (op == 1)
        {
            int pi, xi, ci;
            cin >> pi >> xi >> ci;
            trr.add(pi, enc.encode(a[pi], c[pi], true));
            a[pi] = xi, c[pi] = ci;
            trr.add(pi, enc.encode(a[pi], c[pi]));
        }
        else
        {
            int l, r;
            cin >> l >> r;
            if ((trr.sum(r) - trr.sum(l - 1) + mod) % mod == 0)
                cout << "YES\n";
            else
                cout << "NO\n";
        }
    }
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
