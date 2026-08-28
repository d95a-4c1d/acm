#include <cstdio>
#include <cmath>
const double PI = 3.1415926535897932384626433832795;
int main(void)
{
    int n;
    scanf("%d", &n);
    printf("%.9lf", (double)1.0 / tan(PI / (double)n));
    return 0;
}