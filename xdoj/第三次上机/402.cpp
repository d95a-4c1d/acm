#include <stdio.h>

int main(void)
{
    for (int i = 0; i < 4; ++i)
    {
        int c = getchar();
        if (c >= 'A' && c <= 'Z')
            c += 'a' - 'A';
        else if (c >= 'a' && c <= 'z')
            c -= 'a' - 'A';
        else if (c >= '0' && c <= '9')
            c = '*';
        else
            c = '@';
        putchar(c);
    }
    putchar('\n');
    return 0;
}
