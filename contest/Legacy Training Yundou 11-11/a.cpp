#include <cstdio>

int main(void)
{
    int n, k;
    scanf("%d%d", &n, &k);
    if(k > 1 || n == 1) return printf("0\n"), 0;
    printf("1\n");
    printf("%d ", 1 << (n - 1));
    for(int i = 1; i <= 1 << (n - 2); ++i)
        printf("%d ", i);
    for(int i = (1 << n) - (1 << (n - 2)) + 1; i <= (1 << n); ++i)
        printf("%d ", i);
    printf("\n%d ", 1 << (n - 1));
    for(int i = (1 << (n - 2)) + 1; i <= (1 << n) - (1 << (n - 2)); ++i)
        printf("%d ", i);
    return printf("\n"), 0;
}