#include <array>
#include <iostream>
#include <vector>
#include <format>

using ll = long long;
const size_t N = 1e6 + 5;

template <typename T, size_t SIZE>
using Arr = std::array<T, SIZE>;

template <typename T>
using V = std::vector<T>;

Arr<int, N> c, a, f;
Arr<__int128_t, N> g;
Arr<ll, N> h;
Arr<V<int>, N> e;
__int128_t sum;
ll max;

template <typename T>
bool qmax(T &lhs, const T &rhs) {
    return lhs < rhs ? (lhs = rhs, true) : false;
}

void dfs(int u, int p) {
    for (int v : e[u])
        if (v != p) dfs(v, u);
    sum += a[u];
    f[u] = 1, g[u] = a[u];
    qmax(max, h[u] = a[u]);
    for (int v : e[u]) {
        if (v != p && c[v] == c[u]) {
            sum += f[v] * g[u] + f[u] * g[v];
            qmax(max, h[u] + h[v]);
            f[u] += f[v], g[u] += f[v] * a[u] + g[v];
            qmax(h[u], a[u] + h[v]);
        }
    }
}

int main(void) {
    using std::cin, std::cout, std::format;
    cin.tie(nullptr)->sync_with_stdio(false);

    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i) cin >> c[i];
    for (int i = 1; i <= n; ++i) cin >> a[i];
    for (int i = 1; i <= n - 1; ++i) {
        int u, v;
        cin >> u >> v;
        e[u].push_back(v);
        e[v].push_back(u);
    }

    dfs(1, 0);
    cout << format("{} {}\n", max, sum);
}