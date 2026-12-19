#include <cstdio>
#include <vector>
#include <algorithm>
#include <functional>
using namespace std;


int main(void)
{
    int n;
    scanf("%d", &n);
    vector<double> a(n), b(n);
    for (int i = 0 ; i < n; ++i)
        scanf("%lf%lf", &a[i], &b[i]);
    sort(a.begin(), a.end(), greater<>());
    sort(b.begin(), b.end(), greater<>());
    
    double sa = 0, sb = 0, ans = 0;
    auto pa = a.begin(), pb = b.begin();
    for (int c = 1; c <= 2 * n; ++c)
    {
        if (pa == a.end())
            sb += *pb++;
        else if (pb == b.end())
            sa += *pa++;
        else if (min(*pa + sa, sb) > min(sa, *pb + sb))
            sa += *pa++;
        else
            sb += *pb++;
        ans = max(ans, min(sa, sb) - c);
    }
    printf("%.4lf", ans);
    return 0;
}