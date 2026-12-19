#include <stdio.h>

int main(void)
{
    int n, rev = 0, desc = 0, a[10] = {0};
    scanf("%d", &n);
    do
    {
        int t = n % 10;
        rev = rev * 10 + t;
        ++a[t];
        n /= 10;
    } while (n);
    for (int i = 9; i >= 0; --i)
    {
        for (int j = 0; j < a[i]; ++j)
            desc = desc * 10 + i;
    }
    printf("%d\n", rev + desc);
    return 0;
}
