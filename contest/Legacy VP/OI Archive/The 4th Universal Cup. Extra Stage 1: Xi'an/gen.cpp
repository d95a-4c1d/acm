#include <iostream>
#include <random>
#include <algorithm>
#include <string>
using namespace std;

int main(int argc, char* argv[]) {
    int seed = 12345;
    if (argc > 1) seed = atoi(argv[1]);
    mt19937 rng(seed);

    int T = 10; // 测试用例数
    cout << T << endl;

    for (int tc = 0; tc < T; ++tc) {
        int n = uniform_int_distribution<int>(1, 8)(rng);
        cout << n << endl;

        string s;
        for (int i = 0; i < n; ++i) {
            int c = uniform_int_distribution<int>(0, 2)(rng);
            s += (c == 0 ? 'C' : (c == 1 ? 'P' : 'W'));
        }
        cout << s << endl;
    }

    return 0;
}