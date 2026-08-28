#include <cstdio>
#include <algorithm>
using namespace std;

int main(void)
{
    int T;
    scanf("%d", &T);
    while(T--)
    {
        double n, p1, v1, p2, v2;
        scanf("%lf%lf%lf%lf%lf", &n, &p1, &v1, &p2, &v2);
        if(p1 > p2) swap(p1, p2), swap(v1, v2);
        double ans = min({
            (p1 + n) / v1,
            (n - p1 + n) / v1,
            (p2 + n) / v2,
            (n - p2 + n) / v2,
            max((n - p1) / v1, p2 / v2),
            (n + p1 + n - p2) / (v1 + v2)
        });
        printf("%.10lf\n", ans);
    }
    return 0;
}