#include <iostream>
#include <algorithm>
#include <string>
#include <vector>
#include <functional>
using namespace std;

int main(void)
{
    int k, n;
    cin >> k;
    string s;
    cin >> s, n = s.size();
    vector<int> mp(128), tmp;
    for (int i = 1; i <= 4; ++i)
        mp["lose"[i - 1]] = i;
    int flow = mp[s[0]] != 0;
    for (int i = 1; i <= n; ++i)
    {
        if (i < n && mp[s[i]] && mp[s[i - 1]] < mp[s[i]])
            ++flow;
        else
        {
            if (flow)
                tmp.push_back(flow);
            if (i < n)
                flow = mp[s[i]] != 0;
        }
    }

    sort(tmp.begin(), tmp.end());
    int ans = 0;
    while (!tmp.empty() && k >= (4 - tmp.back()))
        ++ans, k -= (4 - tmp.back()), tmp.pop_back();
    ans += k / 4;
    cout << ans;
}