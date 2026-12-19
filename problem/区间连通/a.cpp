#include <cstdio>
#include <cctype>
#include <functional>
#include <algorithm>
#include <utility>
#include <vector>
#include <set>
#define rep(i, l, r) for(int i = l, i##e = r; i <= i##e; ++i)
using namespace std;

namespace FR
{
    #define gc() (p1==p2&&(p2=(p1=buf)+fread(buf,1,SIZE,stdin),p1==p2)?EOF:*p1++)
    const int SIZE = 1 << 20;
    char buf[SIZE], *p1 = buf, *p2 = buf;
    int rd(void)
    {
        int x = 0;
        char ch = gc();
        while(!isdigit(ch)) ch = gc();
        while(isdigit(ch)) x = 10 * x + ch - '0', ch = gc();
        return x;
    }
} using FR::rd;

const int MAXN = 2e5 + 5;
pair<int, int> rails[MAXN];

int main(void)
{
    int n = rd(), m = rd(), x = rd(), l, r;
    rep(i, 1, m) l = rd(), r = rd(), rails[i] = {l, r};
    vector<int> ans;
    int flow = -1;
    sort(rails + 1, rails + m + 1);
    rep(i, 1, m)
    {
        auto &ths = rails[i];
        if(ths.first <= flow || (ths.first <= x && x <= ths.second))
        {
            if(ths.second > x) ans.push_back(ths.second);
            if(ths.second > flow) flow = ths.second;
        }
    }
    sort(rails + 1, rails + m + 1, [](const auto &a, const auto &b)
    {
        if(a.second != b.second) return a.second > b.second;
        return a.first > b.first;
    });
    flow = 0x3f3f3f3f;
    rep(i, 1, m)
    {
        auto &ths = rails[i];
        if(flow <= ths.second || (ths.first <= x && x <= ths.second))
        {
            if(ths.first < x) ans.push_back(ths.first);
            if(ths.first < flow) flow = ths.first;
        }
    }
    sort(ans.begin(), ans.end());
    ans.resize(distance(ans.begin(), unique(ans.begin(), ans.end())));
    for(int i : ans) printf("%d ", i);
    printf("\n");
    return 0;
}