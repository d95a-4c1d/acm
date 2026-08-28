#include <cstdio>
#include <random>
using namespace std;

random_device r_dev;
mt19937 mt(r_dev());

const int MAXN = 1e9;

int main(void)
{
    printf("%ld %ld", (mt() % MAXN) + 1, (mt() % MAXN) + 1);
}