#include <stdio.h>

int main(void)
{
    for (int i = 0; i < 26; ++i)
    {
        printf("%c%c", 'a' + i, i == 25 ? '\n' : ' ');
    }
    for (int i = 25; i >= 0; --i)
    {
        printf("%c%c", 'a' + i, i == 0 ? '\n' : ' ');
    }
    return 0;
}
