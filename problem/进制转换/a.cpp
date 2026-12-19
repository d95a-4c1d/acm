#include <cstdio>

char tb[] = "0123456789ABCDEF";

void print(long long x, int p)
{
    if(!x) return;
    print(x / p, p);
    putchar(tb[x % p]);
}

int main(void)
{
    long long x, p;
    scanf("%lld%lld", &x, &p);
    return print(x, p), 0;
}