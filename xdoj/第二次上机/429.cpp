#include <stdio.h>

int main(void)
{
    double n, ans = 0;
    double a[5] = {100000, 100000, 200000, 400000, 2000000};
    double b[5] = {0.1, 0.075, 0.05, 0.03, 0.01};
    scanf("%lf", &n);
    for (int i = 0; i < 5 && n > 0; ++i)
    {
        double t = n < a[i] ? n : a[i];
        ans += t * b[i];
        n -= t;
    }
    printf("%.1f\n", ans);
    return 0;
}
