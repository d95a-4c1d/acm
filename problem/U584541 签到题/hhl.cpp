#include <iostream>
#include <cstdio>
int a, b, c, A, B, C, D;
int main(void)
{
    std::cin >> a;
    if (a % 2 == 0)
    {
        b = 1;
    }
    else
    {
        b = 0;
    }
    if (a > 4 && a <= 12)
    {
        c = 1;
    }
    else
    {
        c = 0;
    }
    A = b && c;
    B = b || c;
    if (b == 1 && c == 0)
        C = 1;
    if (b == 0 && c == 1)
    {
        C = 1;
    }
    if (b == 0 && c == 0)
    {
        D = 1;
    }
    else
    {
        D = 0;
    }
    printf("%d %d %d %d", A, B, C, D);
    return 0;
}