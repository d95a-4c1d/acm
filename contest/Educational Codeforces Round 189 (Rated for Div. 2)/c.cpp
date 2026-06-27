#include <climits>
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

const int INF = 0x3f3f3f3f;

int main(void)
{
    int T;
    cin >> T;
    for (int t = 1; t <= T; ++t)
    {
        int n;
        cin >> n;
        string s[2];
        int f = 0, g = 0, h = 0;
        cin >> s[0] >> s[1];
        f = s[0] != s[1];
        for (int i = 1; i < n; ++i)
        {
            h = g, g = f;
            int cost0 = (s[0][i] != s[0][i - 1]) + (s[1][i] != s[1][i - 1]);
            int cost1 = s[0][i] != s[1][i];
            f = min(g + cost1, h + cost0);
        }
        cout << f << '\n';
    }
}