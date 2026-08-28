#include <cstdio>

int main(void)
{
    int a,b,R,V,M;
    scanf("%d%d%d%d%d", &b, &a, &R, &V, &M);
    int r = a * R + 2 * b * 2 * R;
    int v = a * V + 2 * b * 3 * V;
    int m = a * M + 2 * b * 3 * M;
    return printf("%d %d %d\n", r, v, m), 0;
}