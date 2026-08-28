#include <cstdio>
#include <random>
using namespace std;

random_device r_dev;
mt19937 mt(r_dev());

int main(void)
{
    printf("%ld %ld", (mt() % 1000) + 1, (mt() % 1000) / (mt() % 10 + 1) + 1);
}