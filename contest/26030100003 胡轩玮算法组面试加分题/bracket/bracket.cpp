#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

int main(void)
{
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);

    string s;
    cin >> s;

    int dep = 0, maxdep = 0, first = -1;
    for (size_t i = 0; i < s.size(); ++i)
    {
        if (s[i] == '(')
        {
            ++dep;
            maxdep = max(maxdep, dep);
            if (first == -1)
                first = i;
        }
        else
        {
            if (--dep < 0)
                return cout << "NO" << '\n' << i + 1, 0;
            if (dep == 0)
                first = -1;
        }
    }
    if (first == -1)
        cout << "YES" << '\n' << maxdep;
    else
        cout << "NO" << '\n' << first + 1;
}