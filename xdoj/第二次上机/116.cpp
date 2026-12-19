#include <stdio.h>

int main(void)
{
    double n, ans;
    scanf("%lf", &n);
    if (n <= 110)
        ans = n * 0.5;
    else if (n <= 210)
        ans = 55 + (n - 110) * 0.55;
    else
        ans = 110 + (n - 210) * 0.7;
    printf("%.2f\n", ans + 1e-8);
    return 0;
}
