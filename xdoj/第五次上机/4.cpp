#include <stdio.h>
#include <string.h>

int main(void)
{
    char s[256], a[128][24], t[24];
    int n = 0;
    fgets(s, sizeof(s), stdin);
    char *p = strtok(s, " \r\n");
    while ((p = strtok(NULL, " \r\n")) != NULL)
    {
        if (p[0] == '-')
            strcpy(a[n++], p);
    }
    for (int i = 0; i < n; ++i)
        for (int j = i + 1; j < n; ++j)
            if (strcmp(a[i], a[j]) > 0)
            {
                strcpy(t, a[i]);
                strcpy(a[i], a[j]);
                strcpy(a[j], t);
            }
    if (!n)
        printf("no");
    for (int i = 0; i < n; ++i)
    {
        if (i && strcmp(a[i], a[i - 1]) == 0)
            continue;
        if (i)
            putchar(' ');
        printf("%s", a[i]);
    }
    putchar('\n');
    return 0;
}
