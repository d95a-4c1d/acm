#include <cstdio>
#include <utility>
#include <cstdlib>
typedef long long ll;
bool isdigit(char c)
{
    return '0' <= c && c <= '9';
}
inline ll read()
{
    ll read_result = 0, is_below_0 = 0;
    char now_ch = 0;
    while (!isdigit(now_ch))
    {
        is_below_0 |= now_ch == '-';
        now_ch = getchar();
    }
    while (isdigit(now_ch))
    {
        read_result = (read_result << 3) + (read_result << 1) + (now_ch ^ 48);
        now_ch = getchar();
    }
    return is_below_0 ? -read_result : read_result;
}

int main(void)
{
    int n = read();
    int curr = -1, count = 0;
    while (n--)
    {
        int a = read();
        if (count == 0) curr = a;
        if (a == curr) count++;
        else count--;
    }
    printf("%d", curr);
    return 0;
}