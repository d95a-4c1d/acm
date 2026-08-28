#include <cstdio>
using namespace std;

int main(void)
{
    int n, e = 0;
    double t = 10.0;
    scanf("%d", &n);
    while (n--)
    {
        double x;
        int a;
        scanf("%lf%d", &x, &a);
        if (t - x <= 0.0)
            break;
        else
            t -= x;
        e += a;
    }
    
    int k = 0;
    for (; e - (1 << k) >= 0; ++k)
        e -= (1 << k);
    printf("%d %d\n", k, e);
    return 0;
}