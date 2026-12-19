#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

int main(int argc, char **argv) {
    int seed = argc > 1 ? atoi(argv[1]) : time(0);
    srand(seed);
    int T = 1;
    cout << T << '\n';
    int n = 2 + rand() % 10;
    cout << n << '\n';
    const char ch[] = "CPW";
    for (int i = 0; i < n; ++i)
        cout << ch[rand() % 3];
    cout << '\n';
    return 0;
}
