#include <stdio.h>
#include <string.h>
#include <ctype.h>

int main(void)
{
    char s[128], a[128], b[128];
    int flag, n;
    scanf("%127s%d%d", s, &flag, &n);
    if (!flag)
        for (int i = 0; s[i]; ++i)
            s[i] = tolower((unsigned char)s[i]);
    while (n--)
    {
        scanf("%127s", a);
        strcpy(b, a);
        if (!flag)
            for (int i = 0; b[i]; ++i)
                b[i] = tolower((unsigned char)b[i]);
        if (strstr(b, s))
            printf("%s\n", a);
    }
    return 0;
}
