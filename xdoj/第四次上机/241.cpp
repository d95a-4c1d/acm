#include <stdio.h>

unsigned long long convert(char s[])
{
    unsigned long long ans = 0;
    int i = 0;
    if (s[0] == '0' && (s[1] == 'x' || s[1] == 'X'))
        i = 2;
    for (; s[i]; ++i)
    {
        int t;
        if (s[i] >= '0' && s[i] <= '9')
            t = s[i] - '0';
        else if (s[i] >= 'a' && s[i] <= 'f')
            t = s[i] - 'a' + 10;
        else
            t = s[i] - 'A' + 10;
        ans = ans * 16 + t;
    }
    return ans;
}

int main(void)
{
    char s[100];
    scanf("%99s", s);
    printf("%llu\n", convert(s));
    return 0;
}
