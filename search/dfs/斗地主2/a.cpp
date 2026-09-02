#include <iostream>
#include <algorithm>
#include <vector>
#include <utility>
#include <unordered_map>
using namespace std;
typedef __uint128_t lll;

struct State
{
    lll s;
    const lll mask = 0xf;
    vector<int> decode(void)
    {
        vector<int> res;
        while(s)
            res.push_back((int)(s & mask)), s >>= 4;
        return res;
    }
    State(vector<int> v) : s(0)
    {
        for(int i : v) s |= (i & mask), s <<= 4;
    }
};

pair<vector<int>, bool> rocket(const vector<int> cards)
{
    vector<int> v = cards;
    int n = v.size();
    if(v[n-1] == 15 && v[n-2] == 14)
        return v.pop_back(), v.pop_back(), make_pair(v, true);
    else return make_pair(v, false);
}

pair<vector<int>, bool> _3s(const vector<int> cards)
{
    vector<int> v = cards;
    vector<pair<int, int>> u;
    for(int i : v)
        if(u.empty() || i != u.back().first)
            u.push_back({i, 1});
        else ++u.back().second;
    int cnt = 0, last = -1, r = -1;
    int bestr = -1, bestcnt = -1;
    for(int i = 0; i < u.size(); ++i)
    {
        if(u[i].second >= 3 && u[i].first == last+1) ++cnt;
        else cnt = 0;
        if(cnt > bestcnt) bestr = i, bestcnt = cnt;
        if(u[i].second >= 3) last = u[i].first;
    }
    if(bestcnt >= 3)
        return v.erase(next(v.begin(), bestr - bestcnt), next(v.begin(), bestr)),
            make_pair(v, true);
    else return make_pair(v, false);
}