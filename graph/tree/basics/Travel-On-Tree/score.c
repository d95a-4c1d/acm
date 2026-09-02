#include <stdio.h>

int main(void)
{
    double sum = 0.0;
    int n = 0;

    printf("输入成绩，输入-1退出: ");
    for (;;)
    {
        double x;
        scanf("%lf", &x);
        while (x != -1 && (x < 0 || x > 100))
        {
            printf("输入不合法，请再次输入: ");
            scanf("%lf", &x);
        }

        if (x == -1)
            break;

        sum += x;
        n++;
        printf("输入下一个成绩，输入-1退出: ");
    }

    if (n == 0)
        printf("没有输入成绩\n");
    else
        printf("%d名学生的平均分为: %.2lf", n, sum / (double)n);
    return 0;
}