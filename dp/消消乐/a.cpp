#include <cstdio>
#include <cctype>
#include <array>
using std::array;

const int MAXN = 2e6 + 5;

array<array<int, 26>, MAXN> lst;
array<int, MAXN> f;
array<char, MAXN> s;

int main(void)
{
    int n;
    long long ans = 0;
    scanf("%d%s", &n, s.data() + 1);
    for(int i = 1; i <= n; ++i)
    {
        s[i] -= 'a';
        int match = lst[i-1][s[i]];
        ans += f[i] = match ? f[match - 1] + 1 : 0;
        for(int j = 0; j < 26; ++j)
            lst[i][j] = j == s[i] ? i : lst[match - 1][j];
    }
    return printf("%lld\n", ans), 0;
}