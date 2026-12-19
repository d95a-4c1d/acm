#include <cstdio>
#include <cstring>
char buf[1 << 20];
int main(void)
{
    while(scanf("%s", buf) != EOF) printf("%d\n", strlen(buf));
    return 0;
}