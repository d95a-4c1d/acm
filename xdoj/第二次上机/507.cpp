#include <stdio.h>

int main(void)
{
    int c, a = 0, b = 0, n = 0;
    while ((c = getchar()) != EOF && c != '!')
    {
        if (c >= 'A' && c <= 'Z')
            ++a;
        else if (c >= 'a' && c <= 'z')
            ++b;
        else if (c >= '0' && c <= '9')
            ++n;
    }
    printf("%d %d %d\n", a, b, n);
    return 0;
}
