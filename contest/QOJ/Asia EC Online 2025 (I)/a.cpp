#include <iostream>
#include <vector>
#include <bitset>
#include <tuple>
#include <unordered_map>
#include <algorithm>
using namespace std;

int main(void)
{
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    int T;
    cin >> T;
    while (T--)
    {
        int s;
        cin >> s;

        vector<tuple<string, int, char, string>> raw(s);
        for (auto &[team, time, problem, status] : raw)
            cin >> team >> problem >> time >> status;
        sort(raw.begin(), raw.end());

        unordered_map<string, tuple<bitset<26>, int>> res;
        for (const auto &[time, team, problem, status] : raw)
        {
            if (status == "Unknown")
                mp[team + '$']
        }
    }
}