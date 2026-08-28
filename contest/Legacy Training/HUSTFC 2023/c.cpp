#include <cstdio>
#include <cmath>
const int MAXN = 1e6 + 5;
int p[MAXN];

int main(void)
{
    int n;
    scanf("%d", &n);
    for(int i = 1; i <= n; ++i)
    {
        int a;
        scanf("%d", &a);
        p[a] = i;
    }
    int cnt = 0;
    for(int i = 1; i < n; ++i) if(abs(p[i+1] - p[i]) > 1) ++cnt;
    return printf("%d\n", cnt), 0;
}