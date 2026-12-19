#include <iostream>
#include <algorithm>
#include <string>
#include <vector>
#include <random>
using namespace std;

bool is_beautiful(const string& s) {
    for (int i = 0; i + 1 < s.size(); ++i)
        if (s[i] == s[i+1]) return false;
    return true;
}

// 原重构算法
bool reconstruct_original(vector<char>& s, int ansl, int ansr, char lc, char rc, int cnt[128]) {
    // 复制cnt
    int cnt_copy[128];
    for (int i = 0; i < 128; ++i) cnt_copy[i] = cnt[i];

    // 清空区间
    for (int i = ansl; i <= ansr; ++i)
        s[i] = 0;

    // 放置左边界颜色在奇数位置
    for (int i = ansl + 1; i <= ansr && cnt_copy[lc] > 0; i += 2) {
        --cnt_copy[lc];
        s[i] = lc;
    }

    // 放置右边界颜色在偶数位置
    for (int i = ansr - 1; ansl <= i && cnt_copy[rc] > 0; i -= 2) {
        if (s[i]) --i;
        if (i < ansl) break;
        --cnt_copy[rc];
        s[i] = rc;
    }

    // 填充剩余
    for (int i = ansl; i <= ansr; ++i) {
        if (s[i]) continue;
        char A;
        if (cnt_copy['C']) A = 'C';
        else if (cnt_copy['P']) A = 'P';
        else A = 'W';
        --cnt_copy[A];
        s[i] = A;
    }

    // 检查是否漂亮
    return is_beautiful(string(s.begin() + 1, s.begin() + s.size() - 1));
}

bool judge_condition(const vector<char>& s, int l, int r, int len) {
    int cnt[128] = {0};
    for (int i = l + 1; i <= r - 1; ++i)
        ++cnt[s[i]];

    int num[3] = {cnt['C'], cnt['P'], cnt['W']};
    sort(num, num + 3);

    // 条件1
    if (num[2] > num[0] + num[1] + 1)
        return false;

    // 条件2
    if (s[l] == s[r] && cnt[s[l]] * 2 + 1 > len - 2)
        return false;

    // 条件3
    if (cnt[s[l]] * 2 > len - 2 || cnt[s[r]] * 2 > len - 2)
        return false;

    return true;
}

int main() {
    mt19937 rng(12345);
    const int TESTS = 10000;
    const int MAX_N = 10;

    int failures = 0;

    for (int test = 0; test < TESTS; ++test) {
        int n = uniform_int_distribution<int>(1, MAX_N)(rng);
        vector<char> s(n + 2, '$');

        // 随机生成字符串
        string colors = "CPW";
        for (int i = 1; i <= n; ++i)
            s[i] = colors[uniform_int_distribution<int>(0, 2)(rng)];

        // 寻找所有可能的区间
        for (int l = 1; l <= n; ++l) {
            for (int r = l; r <= n; ++r) {
                int len = r - l + 1;
                if (len < 2) continue; // 区间至少长度2

                // 检查judge条件
                if (judge_condition(s, l-1, r+1, len + 2)) {
                    // 获取内部字符计数
                    int cnt[128] = {0};
                    for (int i = l; i <= r; ++i)
                        ++cnt[s[i]];

                    char lc = s[l-1];
                    char rc = s[r+1];

                    // 尝试用原算法重构
                    vector<char> s_copy = s;
                    bool success = reconstruct_original(s_copy, l, r, lc, rc, cnt);

                    if (!success) {
                        ++failures;
                        cout << "Failure #" << failures << ":\n";
                        cout << "n=" << n << " s=";
                        for (int i = 1; i <= n; ++i) cout << s[i];
                        cout << "\n";
                        cout << "Interval [" << l << "," << r << "] len=" << len << "\n";
                        cout << "lc=" << lc << " rc=" << rc << "\n";
                        cout << "cnt: C=" << cnt['C'] << " P=" << cnt['P'] << " W=" << cnt['W'] << "\n";

                        // 输出重构后的字符串
                        cout << "Reconstructed: ";
                        for (int i = 1; i <= n; ++i) cout << s_copy[i];
                        cout << "\n";

                        // 检查哪里不漂亮
                        for (int i = 1; i < n; ++i) {
                            if (s_copy[i] == s_copy[i+1])
                                cout << "Adjacent same at " << i << "-" << i+1 << ": " << s_copy[i] << s_copy[i+1] << "\n";
                        }
                        cout << "---\n";

                        if (failures >= 10) {
                            cout << "Too many failures, stopping.\n";
                            return 0;
                        }
                    }
                }
            }
        }
    }

    cout << "Total failures: " << failures << " out of " << TESTS << " tests.\n";
    return 0;
}