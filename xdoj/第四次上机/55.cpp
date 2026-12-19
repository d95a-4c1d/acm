#include <stdio.h>

int main(void)
{
    int n;
    double a = 2, b = 1, sum = 0;
    scanf("%d", &n);
    for (int i = 0; i < n; ++i)
    {
        sum += a / b;
        double t = a + b;
        b = a;
        a = t;
    }
    printf("%.2f\n", sum);
    return 0;
}
