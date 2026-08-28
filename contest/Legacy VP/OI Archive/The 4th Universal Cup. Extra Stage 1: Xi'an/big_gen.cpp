#include <iostream>
#include <random>
#include <algorithm>
#include <string>
using namespace std;

int main(int argc, char* argv[]) {
    int seed = 12345;
    if (argc > 1) seed = atoi(argv[1]);
    mt19937 rng(seed);

    int T = 20; // 测试用例数
    cout << T << endl;

    for (int tc = 0; tc < T; ++tc) {
        // 随机选择n：小、中、大混合
        int type = uniform_int_distribution<int>(0, 2)(rng);
        int n;
        if (type == 0) {
            n = uniform_int_distribution<int>(1, 10)(rng); // 小
        } else if (type == 1) {
            n = uniform_int_distribution<int>(11, 50)(rng); // 中
        } else {
            n = uniform_int_distribution<int>(51, 100)(rng); // 大
        }
        cout << n << endl;

        string s;
        // 生成随机字符串，但可以控制一些模式以增加挑战性
        int pattern = uniform_int_distribution<int>(0, 3)(rng);
        if (pattern == 0) {
            // 完全随机
            for (int i = 0; i < n; ++i) {
                int c = uniform_int_distribution<int>(0, 2)(rng);
                s += (c == 0 ? 'C' : (c == 1 ? 'P' : 'W'));
            }
        } else if (pattern == 1) {
            // 生成可能有很多相邻相同的字符串
            for (int i = 0; i < n; ++i) {
                if (i > 0 && uniform_int_distribution<int>(0, 2)(rng) == 0) {
                    // 50%概率与前一个字符相同
                    s += s.back();
                } else {
                    int c = uniform_int_distribution<int>(0, 2)(rng);
                    s += (c == 0 ? 'C' : (c == 1 ? 'P' : 'W'));
                }
            }
        } else if (pattern == 2) {
            // 生成几乎漂亮的字符串（只有少数问题）
            // 先生成漂亮字符串
            char prev = 'C';
            for (int i = 0; i < n; ++i) {
                vector<char> choices;
                for (char c : {'C', 'P', 'W'}) {
                    if (c != prev) choices.push_back(c);
                }
                prev = choices[uniform_int_distribution<int>(0, choices.size()-1)(rng)];
                s += prev;
            }
            // 随机引入一些相邻相同，仅在n>=2时
            if (n >= 2) {
                int max_flaws = min(5, n/2);
                if (max_flaws >= 1) {
                    int flaws = uniform_int_distribution<int>(1, max_flaws)(rng);
                    for (int f = 0; f < flaws; ++f) {
                        int pos = uniform_int_distribution<int>(0, n-2)(rng);
                        s[pos+1] = s[pos];
                    }
                }
            }
        } else {
            // 生成全是同一字符的极端情况
            char c = "CPW"[uniform_int_distribution<int>(0, 2)(rng)];
            s = string(n, c);
        }

        cout << s << endl;
    }

    return 0;
}