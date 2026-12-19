#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

int main(int argc, char **argv) {
    int seed = argc > 1 ? atoi(argv[1]) : time(0);
    srand(seed);
    int T = 5; // Multiple test cases
    cout << T << '\n';
    for (int t = 0; t < T; ++t) {
        int n = 100000 + rand() % 100000;
        cout << n << '\n';
        const char ch[] = "CPW";
        for (int i = 0; i < n; ++i)
            cout << ch[rand() % 3];
        cout << '\n';
    }
    return 0;
}
