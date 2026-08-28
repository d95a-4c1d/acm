#include <random>
#include <string>
#include <fstream>
#include <iostream>
using namespace std;

random_device rdev;

mt19937_64 mt(rdev());

int main(void)
{
    char s[] = "type0.in", t[] = "type0.out";
    for (int i = 0; i < 10; ++i)
    {
        t[4] = s[4] = '0' + i;
        ofstream of1(s), of2(t);
        long long n = mt() % (long long)1e18 + 1;
        of1 << n;
        of2 << ((n % 2 == 1) ? "YES" : "N0");
    }
}