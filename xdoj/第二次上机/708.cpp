#include <stdio.h>

int main(void)
{
    int m, a = 0, b = 0, sum_even = 0, sum_odd = 0;
    scanf("%d", &m);
    for (int i = 0; a < m || b < m - 1; ++i)
    {
        int t = 3 * i * i + 2 * i + 1;
        if (t <= 100)
            continue;
        if (t % 2 == 0 && a < m)
        {
            sum_even += t;
            ++a;
        }
        if (t % 2 && b < m - 1)
        {
            sum_odd += t;
            ++b;
        }
    }
    printf("%d %d\n", sum_even, sum_odd);
    return 0;
}
