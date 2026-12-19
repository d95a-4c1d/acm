#include <stdio.h>
double function(int);
int main(void) { int n; scanf("%d", &n); printf("%f\n", function(n)); return 0; }
double function(int n)
{
    if (n == 1)
        return 1;
    return 1 / (1 + function(n - 1));
}
