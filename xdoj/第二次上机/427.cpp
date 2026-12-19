#include <stdio.h>
#include <math.h>

int main(void)
{
    double a, b, c, d;
    scanf("%lf%lf%lf", &a, &b, &c);
    d = b * b - 4 * a * c;
    if (d < 0)
        printf("no\n");
    else if (d == 0)
        printf("%.1f\n", -b / (2 * a));
    else
        printf("%.1f %.1f\n", (-b + sqrt(d)) / (2 * a), (-b - sqrt(d)) / (2 * a));
    return 0;
}
