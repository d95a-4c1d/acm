#include <stdio.h>
#include <string.h>
#include <ctype.h>

int match(char p[], char s[])
{
    int a[128][128] = {0};
    a[0][0] = 1;
    for (int i = 1; p[i - 1]; ++i)
    {
        if (p[i - 1] == '*')
            a[i][0] = a[i - 1][0];
        for (int j = 1; s[j - 1]; ++j)
        {
            if (p[i - 1] == '*')
                a[i][j] = a[i - 1][j] || a[i][j - 1];
            else if (p[i - 1] == '?' || p[i - 1] == s[j - 1])
                a[i][j] = a[i - 1][j - 1];
        }
    }
    return a[strlen(p)][strlen(s)];
}

char *trim(char s[])
{
    while (isspace((unsigned char)*s))
        ++s;
    int n = strlen(s);
    while (n && isspace((unsigned char)s[n - 1]))
        s[--n] = '\0';
    return s;
}

int main(void)
{
    int n, found = 0, c;
    char p[128], line[256];
    scanf("%d%127s", &n, p);
    while ((c = getchar()) != '\n' && c != EOF)
        ;
    while (n-- && fgets(line, sizeof(line), stdin))
    {
        char *key = trim(line);
        if (*key == '%')
            continue;
        char *value = strchr(key, ':');
        if (!value)
            continue;
        *value++ = '\0';
        key = trim(key);
        value = trim(value);
        if (match(p, key))
        {
            printf("%s:%s\n", key, value);
            found = 1;
        }
    }
    if (!found)
        printf("not found!\n");
    return 0;
}
