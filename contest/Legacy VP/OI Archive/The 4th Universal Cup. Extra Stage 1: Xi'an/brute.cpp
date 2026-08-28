#include <iostream>
#include <algorithm>
#include <string>
#include <vector>
using namespace std;

bool is_beautiful(const string& s) {
    for (int i = 0; i + 1 < s.size(); ++i)
        if (s[i] == s[i+1]) return false;
    return true;
}

int main() {
    int T;
    cin >> T;
    while (T--) {
        int n;
        string s;
        cin >> n >> s;

        // 检查是否已经漂亮
        if (is_beautiful(s)) {
            cout << "Beautiful" << endl;
            continue;
        }

        bool found = false;
        int best_len = n + 1, best_l = -1, best_r = -1;
        string best_str;

        // 枚举所有区间
        for (int l = 0; l < n; ++l) {
            for (int r = l; r < n; ++r) {
                int len = r - l + 1;
                if (len > best_len) continue; // 剪枝

                string t = s;
                // 生成区间内所有排列
                string interval = t.substr(l, len);
                sort(interval.begin(), interval.end());
                do {
                    for (int i = 0; i < len; ++i)
                        t[l + i] = interval[i];
                    if (is_beautiful(t)) {
                        if (len < best_len) {
                            best_len = len;
                            best_l = l + 1; // 1-indexed
                            best_r = r + 1;
                            best_str = t;
                            found = true;
                        }
                    }
                } while (next_permutation(interval.begin(), interval.end()));
            }
        }

        if (!found) {
            cout << "Impossible" << endl;
        } else {
            cout << "Possible" << endl;
            cout << best_l << " " << best_r << endl;
            cout << best_str << endl;
        }
    }
    return 0;
}