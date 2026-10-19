#include <iostream>
#include <unordered_map>
#include <algorithm>
using namespace std;

const int INF = 0x3f3f3f3f;

void sort_int(int &a, int &b, int &c)
{
    int arr[3] = {a, b, c};
    sort(arr, arr + 3);
    a = arr[0], b = arr[1], c = arr[2];
}

int ed(int x, int n)
{
    return x <= n ? n / (n / x) : INF;
}
int cost(int x, int a, int b, int c)
{
    return a + b + c - x * (a / x + b / x + c / x);
}

struct Vert
{
    int a, b, c;
};

struct VertEqual
{
    bool operator()(const Vert &lhs, const Vert &rhs) const noexcept
    {
        return lhs.a == rhs.a && lhs.b == rhs.b && lhs.c == rhs.c;
    }
};

struct VertHash
{
    size_t operator()(const Vert &u) const noexcept
    {
        using ull = unsigned long long;
        using UInt = unsigned int;
        ull h = ((ull)(UInt)u.a << 27) | (UInt)u.b;
        h = h * 0x9E3779B97F4A7C15ULL + (UInt)u.c;
        h ^= h >> 32;
        return (size_t)h;
    }
};

unordered_map<Vert, int, VertHash, VertEqual> cache;
int dfs(int lim, int a, int b, int c)
{
    if (a + b + c == 0)
        return 0;
    // Each nonzero number needs at least one unit before it reaches zero.
    int lower = (a != 0) + (b != 0) + (c != 0);
    if (lim <= lower)
        return lim;
    sort_int(a, b, c);
    Vert u{a, b, c};
    auto it = cache.find(u);
    // Nonnegative cache entries are exact; negative entries encode lower bounds.
    if (it != cache.end())
    {
        if (it->second >= 0) return min(lim, it->second);
        if (-it->second >= lim) return lim;
    }
    int ans = min(lim, __builtin_popcount((unsigned)a) +
                       __builtin_popcount((unsigned)b) +
                       __builtin_popcount((unsigned)c));
    // In each quotient block, the right endpoint minimizes remainder cost.
    // Composite radices are safe: splitting r = p*q only reduces the cost.
    for (int l = 2, r; ans > lower; l = r + 1)
    {
        int ra = ed(l, a), rb = ed(l, b), rc = ed(l, c);
        r = min(min(ra, rb), rc);

        int cur = cost(r, a, b, c);
        int child_lower = (a >= r) + (b >= r) + (c >= r);
        if (cur + child_lower >= ans)
        {
            if (c < r) break;
            continue;
        }
        int res = dfs(ans - cur, a / r, b / r, c / r);
        ans = min(ans, cur + res);
        if (c < r)
            break;
    }
    // A failed bounded search still proves a reusable lower bound.
    cache[u] = ans < lim ? ans : -lim;
    return ans;
}

int main(void)
{
    int a, b, c;
    cin >> a >> b >> c;
    int best = dfs(INF, a, b, c);
    cout << best << '\n';
    return 0;
}