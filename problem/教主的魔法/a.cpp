#include <cmath>
#include <cstdio>
#include <cctype>
#include <string>
#include <vector>
#include <utility>
#include <algorithm>
using namespace std;

namespace FR
{
    const int SIZE = 1 << 20;
    char buf[SIZE], *p1 = buf, *p2 = buf;
    #define gc() (p1==p2&&(p2=(p1=buf)+fread(buf,1,SIZE,stdin),p1==p2)?EOF:*p1++)
    int rd(void)
    {
        int x = 0, ch = gc();
        while(!isdigit(ch)) ch = gc();
        while(isdigit(ch)) x = 10 * x + ch - '0', ch = gc();
        return x;
    }
    string rs(void)
    {
        string s = "";
        char ch = gc();
        while(!isalpha(ch)) ch = gc();
        while(isalpha(ch)) s += ch, ch = gc();
        return s;
    }
}
using FR::rd;
using FR::rs;

auto cmp2 = [](auto a, auto b) ->bool {
    return a.second < b.second;
};

struct block
{
    int l, r, tag;
    vector<pair<int, int>> a;
    block(int *p, int ql, int qr) :
        l(ql), r(qr), tag(0), a(qr - ql + 1)
    {
        for(int i = l; i <= r; ++i)
            a[i - l] = make_pair(p[i], i);
        sort(a.begin(), a.end());
    }
    int que(int ql, int qr, int c)
    {
        if(qr < l || r < ql) return 0;
        c -= tag;
        if(ql <= l && r <= qr)
            return a.end() - lower_bound(a.begin(), a.end(), make_pair(c, 0));
        sort(a.begin(), a.end(), cmp2);
        int ans = 0;
        for(int i = max(ql, l); i <= min(r, qr); ++i)
            if(a[i - l].first >= c) ++ans;
        sort(a.begin(), a.end());
        return ans;
    }
    void mdfy(int ql, int qr, int c)
    {
        if(qr < l || r < ql) return;
        if(ql <= l && r <= qr) return tag += c, void();
        sort(a.begin(), a.end(), cmp2);
        for(int i = max(ql, l); i <= min(r, qr); ++i) a[i - l].first += c;
        sort(a.begin(), a.end());
    }
};

int main(void)
{
    int n = rd(), q = rd();
    int sz = sqrt(n);
    vector<int> a(n + 5);
    for(int i = 1; i <= n; ++i) a[i] = rd();
    vector<block> blks;
    for(int l = 1, r = sz; l <= n; l += sz, r += sz)
        blks.push_back(block(a.data(), l, min(r, n)));
    for(int i = 1; i <= q; ++i)
    {
        string op = rs();
        int l = rd(), r = rd(), c = rd(), ans = 0;
        if(op == "M") for(auto &i : blks) i.mdfy(l, r, c);
        if(op == "A")
        {
            for(auto &i : blks) ans += i.que(l, r, c);
            printf("%d\n", ans);
        }
    }
    return 0;
}