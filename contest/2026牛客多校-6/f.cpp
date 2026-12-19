#include <cstring>
#include <vector>
#include <iostream>
using namespace std;

using uint = unsigned;
const int ALL = (1 << 26) - 1;
static uint dp[1 << 26];
static uint preMask[26];

vector<int> zfunc(const string &s)
{
    int n = s.size();
    vector<int> z(n);
    z[0] = n;
    int l = 0, r = 0;
    for (int i = 1; i < n; ++i)
    {
        if (i <= r)
            z[i] = min(r - i + 1, z[i - l]);
        while (i + z[i] < n && s[z[i]] == s[i + z[i]])
            ++z[i];
        if (i + z[i] - 1 > r)
        {
            l = i;
            r = i + z[i] - 1;
        }
    }
    return z;
}

int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);

    string s;
    cin >> s;
    int n = (int)s.size();

    vector<int> z = zfunc(s);

    uint edgeMask[26] = {0};
    for (int i = 1; i < n; ++i)
    {
        if (z[i] == n - i)
            return cout << 0 << '\n', 0;
            
        int a = s[z[i]] - 'a';
        int b = s[i + z[i]] - 'a';
        if (a != b)
            edgeMask[a] |= (1u << b);
    }

    uint reach[26];
    memcpy(reach, edgeMask, sizeof(reach));
    for (int k = 0; k < 26; ++k)
        for (int i = 0; i < 26; ++i)
            if (reach[i] & (1u << k))
                reach[i] |= reach[k];

    for (int i = 0; i < 26; ++i)
        if (reach[i] & (1u << i))
            return cout << 0 << '\n', 0;

    for (int j = 0; j < 26; ++j)
    {
        uint mask = 0;
        for (int i = 0; i < 26; ++i)
            if (reach[i] & (1u << j))
                mask |= (1u << i);

        preMask[j] = mask;
    }

    dp[0] = 1;
    for (int s = 0; s <= ALL; ++s)
    {
        if (dp[s] == 0)
            continue;

        int available = (~s) & ALL;
        while (available)
        {
            int nxt = __builtin_ctz(available);
            if ((preMask[nxt] & s) == preMask[nxt])
                dp[s | (1u << nxt)] += dp[s];

            available &= (available - 1);
        }
    }

    cout << dp[ALL] << '\n';
    return 0;
}