#include <assert.h>
#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;

const int P = 1e9 + 7;

struct num
{
    int x;
    num(void) : x(0) {}
    num(int _x) : x(_x) {}
    num operator + (const num &a) const {return num((x + a.x) % P);}
    num operator - (const num &a) const {return num((x - a.x) % P);}
    num operator * (const num &a) const {return num((x * a.x) % P);}
    num operator / (const num &a) const {return num((x / a.x) % P);}
    num operator += (const num &a) {return num((x += a.x, x %= P));}
    num operator -= (const num &a) {return num((x -= a.x, x %= P));}
    num operator *= (const num &a) {return num((x *= a.x, x %= P));}
    num operator /= (const num &a) {return num((x /= a.x, x %= P));}
    num operator ++ (void) {return *this += num(1);}
};

struct re
{
    int id, t, x, y, c, s;
    char mark;
    bool operator < (const re &a);
};
typedef vector<re>::iterator it;
auto cmpt = [](const re &a, const re &b){return a.t > b.t;};
auto cmpx = [](const re &a, const re &b){return a.x < b.x;};
auto cmpy = [](const re &a, const re &b){return a.y > b.y;};

bool re::operator<(const re &a)
{
    if(t != a.t) return cmpt(*this, a);
    if(x != a.x) return cmpx(*this, a);
    return cmpy(*this, a);
}

struct cdq
{
    vector<re> tmp;
    vector<num> ans;
    void cdq2(it begin, it end)
    {
        int len = distance(begin, end);
        if(len == 1) return;
        it mid = next(begin, len / 2);
        it l = begin, r = mid, p = tmp.begin();
        num sum = 0, cnt = 0;
        while(l < mid && r < end)
        {
            if(cmpy(*l, *r))
            {
                if(l->mark == 'L')
                    cnt += l->c, sum += l->s;
                *p++ = *l++;
            }
            else
            {
                if(r->mark == 'R')
                    ans[r->t] += cnt * r->s + sum;
                *p++ = *r++;
            }
        }
        while(l < mid) *p++ = *l++;
        while(r < end) *p++ = *r++;
        copy(tmp.begin(), p, begin);
    }
    void cdq1(it begin, it end)
    {
        int len = distance(begin, end);
        if(len == 1) return;
        it mid = next(begin, len / 2);
        re pivot = *mid;
        cdq1(begin, mid), cdq1(mid, end);
        for(it p = begin; p < end; ++p)
            p->mark = *p < pivot ? 'L' : 'R';
        // merge(begin, mid, mid, end, tmp.begin(), cmpx);
        // copy(tmp.begin(), next(tmp.begin(), len), begin);
        stable_sort(begin, end, cmpx);
        cdq2(begin, end);
        // copy(tmp.begin(), next(tmp.begin(), len), begin);
    }
    cdq(vector<re> &a, int m) : tmp(a.size()), ans(m + 1)
    {
        cdq1(a.begin(), a.end());
    }
};

int main(void)
{
    int n, m;
    scanf("%d%d", &n, &m);
    vector<re> a(n);
    for(re &i : a) scanf("%d%d", &i.x, &i.s);
    for(re &i : a) i.id = 0, i.t = 0, i.y = i.x, i.c = 1;
    a.reserve(n + 6 * m);
    for(int t = 1; t <= m; ++t)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        // del
        a.push_back({0, t, a[x].x, a[x].y, -a[x].c, -a[x].s});
        a.push_back({0, t, a[y].x, a[y].y, -a[y].c, -a[y].s});

        // que
        a.push_back({0, t, a[x].x, a[x].y, -a[x].c, -a[x].s});
        a.push_back({0, t, a[y].x, a[y].y, -a[y].c, -a[y].s});
        a.push_back({0, t, a[x].x, a[x].y, -a[x].c, -a[x].s});
        a.push_back({0, t, a[y].x, a[y].y, -a[y].c, -a[y].s});
        swap(a[x].y, a[y].y);
    }
    sort(a.begin(), a.end(), cmpt);
    auto res = cdq(a, m).ans;
    for(const num &i : res) printf("%d\n", i.x);
    return 0;
}
