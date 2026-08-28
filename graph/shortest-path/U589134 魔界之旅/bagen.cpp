#include <iostream>
#include <fstream>
#include <cmath>
#include <random>
using namespace std;

int sign(int x)
{
    return x < 0 ? -1 : 1;
}

random_device rdev;
mt19937_64 mt(rdev());

int main(void)
{
    ofstream oin("battle9.in");
    ofstream out("battle9.out");
    int n = 1000;
    oin << n << '\n';
    int x_ = 0, y_ = 0;
    while (n--)
    {
        int x, y, r;

        r = mt() % 20 + 1;
        x = x_ + 1 * (mt() % r + 1) - 1 * r;
        y = y_ + 1 * (mt() % r + 1) - 1 * r;

        oin << x << ' ' << y << ' ' << r << '\n';

        if (abs(x_ - x) >= r || abs(y_ - y) >= r)
        {
            out << x_ << ' ' << y_ << '\n';
            continue;
        }

        if (abs(x_ - x) >= abs(y_ - y))
        {
            x_ = sign(x_ - x) * r + x;
        }
        else
        {
            y_ = sign(y_ - y) * r + y;
        }

        out << x_ << ' ' << y_ << '\n';
    }

    return 0;
}