#include <algorithm>
#include <array>
#include <format>
#include <iostream>
#include <string>
#include <vector>

using ll = long long;
const size_t N = 1e6 + 5;

template <typename T, size_t SIZE>
using Arr = std::array<T, SIZE>;

template <typename T>
using V = std::vector<T>;

template <typename T>
bool qmax(T& lhs, const T& rhs) {
    return lhs < rhs ? (lhs = rhs, true) : false;
}

struct Info {
    int c, a, cnt;
    ll max;
    __int128_t sum;
};

Arr<Info, N> is;
Arr<V<int>, N> e;
__int128_t sum;
ll max;

void merge(Info& u, const Info& v) {
    if (u.c != v.c) return;
    sum += v.cnt * u.sum + u.cnt * v.sum;
    qmax(max, u.max + v.max);
    u.cnt += v.cnt;
    u.sum += (ll)v.cnt * u.a + v.sum;
    qmax(u.max, u.a + v.max);
}

void dfs(int u, int p) {
    is[u].cnt = 1;
    is[u].max = is[u].sum = is[u].a;
    sum += is[u].a, qmax(max, (ll)is[u].a);
    for (int v : e[u])
        if (v != p) dfs(v, u);
    for (int v : e[u])
        if (v != p) merge(is[u], is[v]);
}

int main(void) {
    using std::cin, std::cout, std::format;
    cin.tie(nullptr)->sync_with_stdio(false);

    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i) cin >> is[i].c;
    for (int i = 1; i <= n; ++i) cin >> is[i].a;
    for (int i = 1; i <= n; ++i) {
        is[i].cnt = 1;
        is[i].max = is[i].sum = is[i].a;
    }
    for (int i = 1; i <= n - 1; ++i) {
        int u, v;
        cin >> u >> v;
        e[u].push_back(v);
        e[v].push_back(u);
    }

    dfs(1, 0);
    cout << max << ' ';
    if (sum == 0) return cout << 0, 0;
    std::string s;
    while (sum > 0) {
        s.push_back(char('0' + sum % 10));
        sum /= 10;
    }
    std::reverse(s.begin(), s.end());
    cout << s;
}