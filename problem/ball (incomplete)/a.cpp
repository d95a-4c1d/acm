#include <cstdio>

const int MAXN = 1e5 + 114;
struct node
{
    int num;
    int cnt;
} a[MAXN];

int main(void)
{
    int n;
    scanf("%d", &n);
    for(int i = 1; i <= n; i++)
    {
        int k, c;
        scanf("%d%d", &k, &c);
        a[i] = {c, k};
    }
    ;
}