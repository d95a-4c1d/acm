#include <cstdio>

int main(void)
{
    int T; scanf("%d", &T);
    while(T--)
    {
        int x; scanf("%d", &x);
        //int tmp = 101;
        bool flag = false;
        for(int i = 1; i <= 12; i++, x -= 101)
        {
            if(x >= 0 && x % 11 == 0)
            {
                flag = true;
                break;
            }
        }
        puts(flag ? "YES" : "NO");
    }
    return 0;
}