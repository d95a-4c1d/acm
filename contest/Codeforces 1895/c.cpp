#include <iostream>
#include <string>
#include <algorithm>
using namespace std;
const int MAXN = 2e5 + 5;
int s[MAXN][6], f[MAXN][6], len[MAXN];
string str[MAXN];

int main(void)
{
    int n;
    cin >> n;
    long long ans = 0;
    for(int i = 1; i <= n; ++i) cin >> str[i], len[i] = str[i].length();
    sort(str + 1, str + n + 1, [](auto &a, auto &b) {
        return a.length() < b.length();
    });
    for(int i = 1; i <= n; ++i)
    {
        int sum = 0;
        for(int j = 1; j <= len[i]; ++j)
        {
            int tmp = str[i][j - 1] - '0';
            s[i][j] = s[i][j-1] + tmp;
            sum += tmp;
        }
        ++f[sum][len[i]];
        int tmp = 0;
        for(int j = 0; 2 * j <= len[i]; ++j)
        {
            int suml = s[i][len[i] - j];
            ans += f[2 * suml - s[i][len[i]]][len[i] - 2 * j];
            tmp += f[2 * suml - s[i][len[i]]][len[i] - 2 * j];
        }
        cout << str[i] << ": " << tmp << endl;
    }
    return printf("%lld\n", ans * 2 - n), 0;
}