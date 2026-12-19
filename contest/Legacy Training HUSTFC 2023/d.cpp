#include <cstdio>

int main(void)
{
    int n;
    scanf("%d", &n);
    return puts(n & 1 ? "Kelin" : "Draw"), 0;
}