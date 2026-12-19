#include <stdio.h>
#include <ctype.h>

int main(void)
{
    char s[64];
    scanf("%63s", s);
    for (int i = 0; s[i];)
    {
        char c = s[i++];
        int n = 0;
        while (isdigit((unsigned char)s[i]))
            n = n * 10 + s[i++] - '0';
        if (!n)
            n = 1;
        while (n--)
            putchar(c);
    }
    putchar('\n');
    return 0;
}
