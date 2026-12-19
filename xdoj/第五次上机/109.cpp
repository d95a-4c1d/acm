#include <stdio.h>
#include <string.h>

int main(void)
{
    char s[128];
    int a[256] = {0};
    fgets(s, sizeof(s), stdin);
    s[strcspn(s, "\r\n")] = '\0';
    if (!s[0])
    {
        putchar('\n');
        return 0;
    }
    for (int i = 1; s[i]; ++i)
    {
        unsigned char c = s[i];
        if (c > (unsigned char)s[0])
            putchar(c);
        else
            ++a[c];
    }
    putchar(s[0]);
    for (int i = 0; i < 256; ++i)
        while (a[i]-- > 0)
            putchar(i);
    putchar('\n');
    return 0;
}
