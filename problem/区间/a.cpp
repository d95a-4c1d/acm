#include <cstdio>
#include <vector>
#include <array>
#include <unordered_map>
#include <algorithm>
#define mid ((l + r) / 2)
using namespace std;

const int INF = 0x3f3f3f3f;

struct nd
{
    nd *ls = nullptr, *rs = nullptr;
    int l, r, maxx = 0, tag = 0;
    nd(void) {}
    nd(int ql, int qr) : l(ql), r(qr) {}
    void f(int k) {maxx += k, tag += k;}
    void push(void) {if(ls && rs) ls->f(tag), rs->f(tag), tag = 0;}
    void pull(void) {maxx = max(ls->maxx, rs->maxx);}
    void mdfy(int ql, int qr, int k)
    {
        if(qr < l || r < ql) return;
        if(ql <= l && r <= qr) return f(k), void();
        push(), ls->mdfy(ql, qr, k), rs->mdfy(ql, qr, k), pull();
    }
    nd *build(void);
};

nd *newnd(int ql, int qr)
{
    static nd pool[(int)2e6], *top = pool;
    return *top = nd(ql, qr), top++;
}

nd *nd::build(void)
{
    if(l != r)
        ls = newnd(l, mid)->build(),
        rs = newnd(mid + 1, r)->build();
    return this;
}

struct re
{
    int l, r, len;
    re(void) {}
    re(int _l, int _r) : l(_l), r(_r), len(r - l + 1){}
    bool operator < (const re &x) const
    {
        return len < x.len;
    }
};

int main(void)
{
    int n, m;
    scanf("%d%d", &n, &m);
    vector<re> line(n);
    vector<int> tb;
    tb.reserve(2 * n);
    for(re &i : line)
    {
        int l, r;
        scanf("%d%d", &l, &r);
        i = re(l, r);
        tb.emplace_back(l), tb.emplace_back(r);
    }
    sort(line.begin(), line.end());
    sort(tb.begin(), tb.end());
    tb.erase(unique(tb.begin(), tb.end()), tb.end());
    unordered_map<int, int> mp;
    for(int i = 0; i < (int)tb.size(); ++i) mp[tb[i]] = i;
    for(re &i : line) i.l = mp[i.l], i.r = mp[i.r];
    nd *tr = newnd(0, tb.size())->build();
    auto l = line.begin(), r = l;
    int ans = INF;
    for(; r != line.end(); ++r)
    {
        tr->mdfy(r->l, r->r, 1);
        while(tr->maxx >= m && l <= r)
        {
            ans = min(ans, r->len - l->len);
            tr->mdfy(l->l, l->r, -1), ++l;
        }
    }
    printf("%d\n", ans < INF ? ans : -1);
    return 0;
}