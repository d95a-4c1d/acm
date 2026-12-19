#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

int main(int argc, char **argv) {
    int seed = argc > 1 ? atoi(argv[1]) : time(0);
    srand(seed);

    int T = 1 + rand() % 5;
    cout << T << '\n';
    while (T--) {
        int n = 2 + rand() % 12; // small for brute force
        cout << n << '\n';
        const char ch[] = "CPW";
        for (int i = 0; i < n; ++i)
            cout << ch[rand() % 3];
        cout << '\n';
    }
    return 0;
}
