#include <cstdio>
#include <algorithm>
using namespace std;

int main(void)
{
    int t;
    scanf("%d", &t);
    while(t--)
    {
        int x, y, k;
        scanf("%d%d%d", &x, &y, &k);
        if(y < x) printf("%d\n", x);
        else
        {
            int x_ = min(x + k, y);
            int ans = x_;
            ans += 2 * (y - x_);
            printf("%d\n", ans);
        }
    }
}