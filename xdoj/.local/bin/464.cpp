#include <stdio.h>
void printFactorial(int);
int main(void) { int n; scanf("%d", &n); printFactorial(n); return 0; }
void printFactorial(int n)
{
    if (n < 0 || n > 1000)
    {
        printf("Invalid input\n");
        return;
    }
    int a[2600] = {1}, len = 1;
    for (int i = 2; i <= n; ++i)
    {
        int carry = 0;
        for (int j = 0; j < len; ++j)
        {
            int t = a[j] * i + carry;
            a[j] = t % 10;
            carry = t / 10;
        }
        while (carry)
        {
            a[len++] = carry % 10;
            carry /= 10;
        }
    }
    for (int i = len - 1; i >= 0; --i)
        printf("%d", a[i]);
    putchar('\n');
}
