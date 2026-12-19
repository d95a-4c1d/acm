#include <iostream>
#include <fstream>
#include <string>
#include <random>
using namespace std;

random_device rdev;
mt19937_64 mt(rdev());


int main(void)
{
    for (int i = 3; i <= 9; ++i)
    {
        int n;
        cin >> n;
        if (n == 1)
        {
            cout << 0;
            continue;
        }
        if (n % 2 == 1)
        {
            cout << '7';
            n -= 3;
            while (n != 0)
            {
                cout << '1';
                n -= 2;
            }
        }
        else
        {
            while (n != 0)
            {
                cout << '1';
                n -= 2;
            }
        }
    }
}