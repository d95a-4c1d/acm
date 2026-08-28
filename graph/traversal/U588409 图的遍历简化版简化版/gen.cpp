#include <cstdio>
#include <random>
using namespace std;

random_device rddv;
mt19937 mt(rddv());

const int N = 100000;
const int M = N / 2;

int np(void)
{
    return mt() % N + 1;
}

int main(void)
{
    printf("%d %d %d\n", N, M, np());
    for (int i = 1; i <= N; ++i)
        printf("%d %d\n", np(), np());
}

/*

./gen > 1.in && ./a < 1.in > 1.out &&
./gen > 2.in && ./a < 2.in > 2.out &&
./gen > 3.in && ./a < 3.in > 3.out &&
./gen > 4.in && ./a < 4.in > 4.out &&
./gen > 5.in && ./a < 5.in > 5.out &&
./gen > 6.in && ./a < 6.in > 6.out &&
./gen > 7.in && ./a < 7.in > 7.out &&
./gen > 8.in && ./a < 8.in > 8.out &&
./gen > 9.in && ./a < 9.in > 9.out &&
./gen > 0.in && ./a < 0.in > 0.out


*/


