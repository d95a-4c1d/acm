#include <cstdio>

int exgcd(int a, int b, int &x, int &y)
{
    if(!b) return x = 1, y = 0, a;
    int d = exgcd(b, a % b, x, y), t = x;
    x = y, y = t - a / b * y;
    return d;
}

int main(void)
{
    int a, b;
    scanf("%d%d", &a, &b);
    int x, y;
    exgcd(a, b, x, y);
    while(x < 0) x += b;
    return printf("%d\n", x), 0;
}