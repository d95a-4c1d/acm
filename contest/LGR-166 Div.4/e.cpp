#include <cstdio>

typedef long long ll;

int main(void)
{
    ll n, s, m;
    scanf("%lld%lld%lld", &n, &s, &m);
    ll A = n - m;
    ll C = (n * s - (int)1e7 * A) / (int)5e6;
    ll B = ((n * s - (int)1e7 * A) % (int)5e6 + n - 1) / n;
    ll D = n - A - C;
    printf("p%lld(+%lld) f%lld l%lld", A, B, C, D);
    return 0;
}