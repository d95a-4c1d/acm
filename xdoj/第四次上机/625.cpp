#include <stdio.h>

void move(int n, char a, char b, char c)
{
    if (n <= 0)
        return;
    move(n - 1, a, c, b);
    printf("%c->%c\n", a, b);
    move(n - 1, c, b, a);
}

int main(void)
{
    int n;
    scanf("%d", &n);
    move(n, 'a', 'b', 'c');
    return 0;
}
