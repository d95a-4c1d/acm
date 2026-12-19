#include <cstdio>
#include <algorithm>
#define rep(i, l, r) for(int i = l, i##e = r; i <= i##e; ++i)
using namespace std;
int main(void)
{
    int y, n, m;
    scanf("%d%d%d", &y, &n, &m);
    int maxx = 0;
    if(y < n) return printf("1\n"), 0;
    int x = n, step = 1;
    rep(i, 1, m)
    {
        int b;
        scanf("%d", &b);
        if(x * b <= y) maxx = max(b, maxx);
    }
    if(maxx == 0) return printf("%d\n", (y + n - 1) / n), 0;
    while(x + n < y) x = x * maxx, ++step;
    while(x < y) ++step, x += n;
    return printf("%d\n", step), 0;
}