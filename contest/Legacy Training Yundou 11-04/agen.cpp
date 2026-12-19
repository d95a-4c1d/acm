#include <cstdio>

int main(void)
{
    const int n = 50000;
    printf("%d\n", n);
    for(int i = 0; i < n; ++i) putchar('1');
    putchar('\n');
    for(int i = 0; i < n; ++i) putchar('1');
    return 0;
}