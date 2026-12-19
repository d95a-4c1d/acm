#include <stdio.h>
#include <string.h>

int main(void)
{
    char s[128], a[128];
    int top = 0;
    fgets(s, sizeof(s), stdin);
    for (int i = 0; s[i]; ++i)
    {
        char c = s[i];
        if (c == '(' || c == '[' || c == '{')
            a[top++] = c;
        else if (c == ')' || c == ']' || c == '}')
        {
            if (!top || (c == ')' && a[top - 1] != '(') ||
                (c == ']' && a[top - 1] != '[') ||
                (c == '}' && a[top - 1] != '{'))
            {
                printf("no\n");
                return 0;
            }
            --top;
        }
    }
    printf("%s\n", top ? "no" : "yes");
    return 0;
}
