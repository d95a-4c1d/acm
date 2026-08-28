#include <bits/stdc++.h>
using namespace std;

const int ALPHA = 26;
const int FULL = (1 << ALPHA) - 1;
static uint32_t dp[1 << ALPHA];          // 256 MB，全局
static uint32_t preMask[ALPHA];

// Z 函数，返回 vector 大小 n+1，z[0] = n，其余 z[i] 为 LCP(s, s[i:])
vector<int> z_function(const string& s) {
    int n = (int)s.size();
    vector<int> z(n + 1, 0);   // 多分配一个，防止越界
    if (n == 0) return z;
    z[0] = n;
    int l = 0, r = 0;
    for (int i = 1; i < n; ++i) {
        if (i <= r)
            z[i] = min(r - i + 1, z[i - l]);
        while (i + z[i] < n && s[z[i]] == s[i + z[i]])
            ++z[i];
        if (i + z[i] - 1 > r) {
            l = i;
            r = i + z[i] - 1;
        }
    }
    return z;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    if (!(cin >> s)) return 0;
    int n = (int)s.size();
    if (n < 2) {   // 题目保证 n>=2，但防御
        cout << 0 << '\n';
        return 0;
    }

    // 1. 计算 Z 数组
    vector<int> z = z_function(s);

    // 2. 提取偏序约束 a -> b
    uint32_t edgeMask[ALPHA] = {0};
    for (int i = 1; i < n; ++i) {
        int lcp = z[i];          // LCP 长度
        // 关键：如果后缀是原串的真前缀，则无解
        if (i + lcp == n) {
            cout << 0 << '\n';
            return 0;
        }
        int a = s[lcp] - 'a';
        int b = s[i + lcp] - 'a';
        if (a != b) {
            edgeMask[a] |= (1u << b);
        }
    }

    // 3. 传递闭包 + 判环
    uint32_t reach[ALPHA];
    memcpy(reach, edgeMask, sizeof(reach));
    for (int k = 0; k < ALPHA; ++k) {
        for (int i = 0; i < ALPHA; ++i) {
            if (reach[i] & (1u << k)) {
                reach[i] |= reach[k];
            }
        }
    }
    for (int i = 0; i < ALPHA; ++i) {
        if (reach[i] & (1u << i)) {
            cout << 0 << '\n';
            return 0;
        }
    }

    // 4. 计算每个字母的前驱掩码
    for (int j = 0; j < ALPHA; ++j) {
        uint32_t mask = 0;
        for (int i = 0; i < ALPHA; ++i) {
            if (reach[i] & (1u << j)) {
                mask |= (1u << i);
            }
        }
        preMask[j] = mask;
    }

    // 5. 状态压缩 DP
    dp[0] = 1;
    for (int mask = 0; mask <= FULL; ++mask) {
        uint32_t cur = dp[mask];
        if (cur == 0) continue;
        int available = (~mask) & FULL;
        while (available) {
            int nxt = __builtin_ctz((unsigned)available);
            if ((preMask[nxt] & mask) == preMask[nxt]) {
                dp[mask | (1u << nxt)] += cur;
            }
            available &= (available - 1);
        }
    }

    cout << dp[FULL] << '\n';
    return 0;
}