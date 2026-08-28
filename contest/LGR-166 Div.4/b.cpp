#include <cstdio>
#include <algorithm>
using namespace std;

int main(void)
{
    int a, b, c, d, M;
    scanf("%d%d%d%d%d", &a, &b, &c, &d, &M);
    if(c * 5 <= M)
    {
        int ans = c * 5 - 20 * (b - d);
        ans = max(ans, 0);
        return printf("%d\n", ans), 0;
    }
    int ans = c * 5 - 20 * (b - d) + 20 * d;
    ans = max(ans, 0);
    return printf("%d\n", ans), 0;
}