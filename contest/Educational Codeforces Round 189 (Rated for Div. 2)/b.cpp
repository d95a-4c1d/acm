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

        REP s[i] = str[i - 1];

        int be = 0, ed = 0;
        REP 

        int len = 0, maxlen = 0, cnt = 0;
        REP maxlen = max(maxlen, len = t[i] ? len + 1 : 0);
        REP if (t[i] && !t[i - 1]) ++cnt;
        if (cnt == 1 && maxlen == 3 || maxlen <= 2)
            cout << "YES\n";
        else
            cout << "NO\n";
    }
}