#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main(void)
{
    int t;
    cin >> t;
    while (t--)
    {
        string str;
        cin >> str;
        int n = str.size();
        vector<char> s(n + 2);
        vector<bool> t(n + 2);

        #define REP for (int i = 1; i <= n; ++i)
        #define NO cout << "NO\n"

        REP s[i] = str[i - 1];
        REP t[i] = s[i] == s[i - 1] || s[i] == s[i + 1] ? 1 : 0;

        int len = 0, maxlen = 0, cnt = 0;
        REP maxlen = max(maxlen, len = t[i] ? len + 1 : 0);
        REP if (t[i] && !t[i - 1]) ++cnt;
    }
}