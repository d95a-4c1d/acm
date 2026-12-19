#include <stdio.h>
#include <ctype.h>

int main(void)
{
    char c, s[128];
    int n, ans = 0;
    scanf(" %c%d%127s", &c, &n, s);
    for (int i = 0; s[i]; ++i)
    {
        if (n ? s[i] == c : tolower((unsigned char)s[i]) == tolower((unsigned char)c))
            ++ans;
    }
    printf("%d\n", ans);
    return 0;
}
