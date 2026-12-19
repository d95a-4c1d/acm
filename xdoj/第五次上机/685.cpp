#include <stdio.h>

int main(void)
{
    int a[256] = {0}, c;
    while ((c = getchar()) != EOF && c != '\n' && c != '\r')
    {
        if (c != '*')
            ++a[c];
    }
    for (int i = 0; i < 256; ++i)
        while (a[i]-- > 0)
            putchar(i);
    putchar('\n');
    return 0;
}
