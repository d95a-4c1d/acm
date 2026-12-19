#include <stdio.h>

void convert(unsigned long long n, char s[], int *len)
{
    if (n >= 10)
        convert(n / 10, s, len);
    s[(*len)++] = '0' + n % 10;
}

int main(void)
{
    long long n;
    char s[32];
    int len = 0;
    scanf("%lld", &n);
    unsigned long long t = n;
    if (n < 0)
    {
        s[len++] = '-';
        t = 0ULL - t;
    }
    convert(t, s, &len);
    s[len] = '\0';
    printf("%s\n", s);
    return 0;
}
