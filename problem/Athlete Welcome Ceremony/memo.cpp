#include <bits/stdc++.h>
using namespace std;

constexpr int MOD = 1000000007;
constexpr int N = 301;

// x、y、z 统计所有位置的服装，包括原本就有服装的位置。
// dfs(x, y, z, last)：前 x+y+z 个位置中，三种服装数量
// 分别为 x、y、z，且最后一个颜色为 last 的方案数。
int memo[N][N][N][3];
int h[N][N][N];
string s;

int dfs(int x, int y, int z, int last) {
    if (x < 0 || y < 0 || z < 0) return 0;
    int pos = x + y + z;
    if (pos == 0) return 0;

    int &ans = memo[x][y][z][last];
    if (ans != -1) return ans;
    ans = 0;

    if (s[pos - 1] != '?' && s[pos - 1] != "abc"[last])
        return ans;

    int cnt[3] = {x, y, z};
    if (cnt[last] == 0) return ans;
    --cnt[last];

    if (pos == 1) return ans = 1;
    for (int prev = 0; prev < 3; ++prev) {
        if (prev == last) continue;
        ans += dfs(cnt[0], cnt[1], cnt[2], prev);
        if (ans >= MOD) ans -= MOD;
    }
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q >> s;
    int fixedCount[3] = {}, unknown = 0;
    for (char ch : s) {
        if (ch == '?') ++unknown;
        else ++fixedCount[ch - 'a'];
    }
    memset(memo, -1, sizeof(memo));

    // 精确使用 x、y、z 件定制服装时，必须有 x+y+z=unknown。
    // 搜索状态统计的是所有服装，因此要加上固定服装数量。
    for (int x = 0; x <= unknown; ++x) {
        for (int y = 0; x + y <= unknown; ++y) {
            int z = unknown - x - y;
            for (int last = 0; last < 3; ++last) {
                h[x][y][z] += dfs(x + fixedCount[0],
                                  y + fixedCount[1],
                                  z + fixedCount[2], last);
                if (h[x][y][z] >= MOD) h[x][y][z] -= MOD;
            }
        }
    }

    // 分三个方向累加，构造三维前缀和。
    for (int x = 1; x <= unknown; ++x)
        for (int y = 0; y <= unknown; ++y)
            for (int z = 0; z <= unknown; ++z) {
                h[x][y][z] += h[x - 1][y][z];
                if (h[x][y][z] >= MOD) h[x][y][z] -= MOD;
            }
    for (int x = 0; x <= unknown; ++x)
        for (int y = 1; y <= unknown; ++y)
            for (int z = 0; z <= unknown; ++z) {
                h[x][y][z] += h[x][y - 1][z];
                if (h[x][y][z] >= MOD) h[x][y][z] -= MOD;
            }
    for (int x = 0; x <= unknown; ++x)
        for (int y = 0; y <= unknown; ++y)
            for (int z = 1; z <= unknown; ++z) {
                h[x][y][z] += h[x][y][z - 1];
                if (h[x][y][z] >= MOD) h[x][y][z] -= MOD;
            }

    while (q--) {
        int x, y, z;
        cin >> x >> y >> z;
        cout << h[min(x, unknown)][min(y, unknown)][min(z, unknown)] << '\n';
    }
}
