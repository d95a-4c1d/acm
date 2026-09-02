#include <iostream>

long long fact(long long x)
{
    return x <= 1 ? 1 : fact(x - 1) * x;
}

int main(void)
{
    std::cout << fact(5) << std::endl;
}