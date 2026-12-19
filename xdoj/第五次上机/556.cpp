#include <stdio.h>
#include <ctype.h>

int main(void)
{
    char a[10][21];
    int c, n = 0;
    while ((c = getchar()) != EOF && c != '\n')
    {
        if (!isdigit((unsigned char)c))
            continue;
        int len = 0, flag = 1, prev = c, d = 0;
        a[n][len++] = c;
        while ((c = getchar()) != EOF && isdigit((unsigned char)c))
        {
            int diff = c - prev;
            if (len == 1)
                d = diff;
            if ((diff != 1 && diff != -1) || diff != d)
                flag = 0;
            a[n][len++] = c;
            prev = c;
        }
        a[n][len] = '\0';
        if (flag)
            ++n;
        if (c == '\n' || c == EOF)
            break;
    }
    for (int i = 0; i < n; ++i)
        printf("%s\n", a[i]);
    return 0;
}
