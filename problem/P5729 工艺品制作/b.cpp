#include <iostream>
#include <vector>
using namespace std;

int a[32][32];

int main(void)
{
    for (int i = 3; i <= 8; ++i)
        for (int j = 4; j <= 9; ++j)
            a[i][j] = 1;
}