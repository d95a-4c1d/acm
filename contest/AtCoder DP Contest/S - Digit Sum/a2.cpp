#include <iostream>
#include <string>
#include <cstring>

using namespace std;

const int MOD = 1e9 + 7;

// 数组开大一点，防止 K 有 10000 位时越界
int dp[10005][105]; // dp[i][j] 表示从第 i 位到最后一位（低位）可以任意填，数字和模 D 为 j 的方案数
int b[10005];

void solve() {
    string s;
    int D;
    cin >> s >> D;
    int n = s.length();

    // 将字符串转为数字，下标从 1 开始
    for (int i = 1; i <= n; ++i) {
        b[i] = s[i - 1] - '0';
    }

    // 1. 预处理后缀 DP
    memset(dp, 0, sizeof(dp));
    dp[n + 1][0] = 1; // 在第 n+1 位（最后面），和为 0 的方案数为 1

    for (int i = n; i >= 1; --i) {
        for (int j = 0; j < D; ++j) {
            for (int k = 0; k <= 9; ++k) {
                // 当前位填 k，那么低位需要提供 j 的和
                dp[i][(j + k) % D] = (dp[i][(j + k) % D] + dp[i + 1][j]) % MOD;
            }
        }
    }

    // 2. 从左到右遍历（高位到低位）统计答案
    long long ans = 0;
    int sum_high = 0; // 记录已经确定的高位数字和

    for (int i = 1; i <= n; ++i) {
        // 当前位选 k < b[i]，此时后面的低位可以随意填
        for (int k = 0; k < b[i]; ++k) {
            // 需要低位提供的余数
            int need = (D - (sum_high + k) % D) % D;
            ans = (ans + dp[i + 1][need]) % MOD;
        }
        // 当前位选 b[i]，继续向低位遍历
        sum_high = (sum_high + b[i]) % D;
    }

    // 加上 K 本身
    if (sum_high == 0) ans = (ans + 1) % MOD;

    // 减去数字 0 的情况（题目要求 1 <= x <= K）
    ans = (ans - 1 + MOD) % MOD;

    cout << ans << "\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    solve();
    return 0;
}