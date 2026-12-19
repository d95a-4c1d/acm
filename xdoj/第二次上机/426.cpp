#include <stdio.h>

int main(void)
{
    long long a, b, c, t;
    scanf("%lld%lld%lld", &a, &b, &c);
    if (a > b)
    {
        t = a;
        a = b;
        b = t;
    }
    if (b > c)
    {
        t = b;
        b = c;
        c = t;
    }
    if (a <= 0 || a + b <= c)
        printf("\262\273\312\307\310\375\275\307\320\316\n");
    else if (a * a + b * b == c * c)
        printf("%lld\n", a * b / 2);
    else
        printf("\306\344\313\373\310\375\275\307\320\316\n");
    return 0;
}
