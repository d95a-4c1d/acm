#include <cstdio>

int main(void)
{
    char a[10], b[10];
    scanf("%s%s", a, b);
    int ans = (a[0] - 'A') + (b[0] - 'A');
    if(ans > 'Z' - 'A') putchar('B'), ans -= 26;
    putchar(ans + 'A'), putchar('\n');
    return 0;
}