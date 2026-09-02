#include <stdio.h>

int main(void)
{
    float score;

    scanf("%d", &score);

    if (0 <= score && score <= 100)
    {
        puts("成功");
    }
}