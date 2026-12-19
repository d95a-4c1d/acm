#include <iostream>

int add(int a, int b)
{
    return a + b;
}

int main(void)
{
    int a, b;
    std::cin >> a >> b;
    std::cout << add(a, b);
}