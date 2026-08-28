#include <cstdio>
typedef unsigned long long ull;

ull f(ull x)
{
    if(x % 4 == 1) return 1;
    if(x % 4 == 2) return x + 1;
    if(x % 4 == 3) return 0;
    return x;
}

int main(void)
{
    ull l, r;
    scanf("%lld %lld", &l, &r);
    ull a = 2 * l - 1, b = 2 * r - 1;
    ull s1 = f((a >> 1) - 1) ^ f(b >> 1);
    ull s2 = (r - l + 1) & 1;
    printf("%lld %lld %lld\n", s1, s2, (s1 << 1) | s2);
    return 0;
}