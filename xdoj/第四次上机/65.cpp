#include <stdio.h>

int sum(int n)
{
    int ans = 0;
    while (n)
    {
        ans += n % 10;
        n /= 10;
    }
    if (ans < 10)
        return ans;
    return sum(ans);
}

int main(void)
{
    int n;
    scanf("%d", &n);
    printf("%d\n", sum(n));
    return 0;
}
