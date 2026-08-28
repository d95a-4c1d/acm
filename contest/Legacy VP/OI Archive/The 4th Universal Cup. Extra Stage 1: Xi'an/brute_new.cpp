#include <iostream>
#include <algorithm>
#include <string>
#include <vector>
using namespace std;

bool is_beautiful(const string &s) {
    for (int i = 0; i + 1 < (int)s.size(); ++i)
        if (s[i] == s[i + 1]) return false;
    return true;
}

int main(void) {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        string s;
        cin >> s;

        if (is_beautiful(s)) {
            cout << "Beautiful" << '\n';
            continue;
        }

        // Try all intervals [l, r], find shortest
        int best_len = n + 1;
        string best_s;
        int best_l = -1, best_r = -1;

        for (int l = 0; l < n; ++l) {
            for (int r = l; r < n; ++r) {
                int len = r - l + 1;
                if (len >= best_len) continue;

                // Extract, sort to get all permutations efficiently
                string sub = s.substr(l, len);
                sort(sub.begin(), sub.end());

                // Try all unique permutations
                do {
                    string t = s;
                    for (int i = 0; i < len; ++i)
                        t[l + i] = sub[i];
                    if (is_beautiful(t)) {
                        best_len = len;
                        best_l = l + 1; // 1-indexed
                        best_r = r + 1;
                        best_s = t;
                        break; // found valid rearrangement for this interval
                    }
                } while (next_permutation(sub.begin(), sub.end()));
            }
        }

        if (best_len > n) {
            cout << "Impossible" << '\n';
        } else {
            cout << "Possible" << '\n';
            cout << best_l << ' ' << best_r << '\n';
            cout << best_s << '\n';
        }
    }
    return 0;
}
