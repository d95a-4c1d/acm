#include <stdio.h>
#include <string.h>

int main(void)
{
    char s[16];
    if (!fgets(s, sizeof(s), stdin))
        return 0;
    s[strcspn(s, "\r\n")] = '\0';
    if (s[0] >= 'A' && s[0] <= 'Z')
        printf("%c\n", s[0] + 'a' - 'A');
    else if (s[0] >= 'a' && s[0] <= 'z')
        printf("%c\n", s[0] - 'a' + 'A');
    else if (s[0] >= '0' && s[0] <= '9')
        printf("%s\312\307\312\375\327\326\n", s);
    else
        printf("%s\312\307\306\344\313\373\327\326\267\373\n", s);
    return 0;
}
