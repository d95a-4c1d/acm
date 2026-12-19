#include <cstdio>
#include <cmath>
#include <vector>
#include <algorithm>
#define int long long
using namespace std;

const int INF = 1e17;

struct re{int i, k;};

struct block
{
    int l, r, maxx;
    vector<int> a;
    void mntn(void)
    {
        maxx = -INF;
        for(int i : a) maxx = max(maxx, i);
    }
    void set(int i, int x)
    {
        if(l <= i && i <= r)
            a[i - l] = x, mntn();
    }
    int que(int ql, int qr) const
    {
        if(qr < l || r < ql) return -INF;
        if(ql <= l && r <= qr) return maxx;
        int ans = -INF;
        for(int i = max(ql, l) - l; i <= min(qr, r) - l; ++i)
            ans = max(ans, a[i]);
        return ans;
    }
    block(const vector<int> &v, int l, int r) :
        a(v.data() + l, v.data() + r + 1) {mntn();}
};

signed main(void)
{
    int n, m;
    scanf("%lld%lld", &n, &m);
    vector<int> a(n + 1);
    for(int i = 1; i <= n; ++i)
        scanf("%lld", &a[i]);
    if(true)
    {
        while(m--)
        {
            int type;
            scanf("%lld", &type);
            if(type == 1)
            {
                int l, r, maxx = -INF;
                scanf("%lld%lld", &l, &r);
                for(int i = l; i <= r; ++i)
                    maxx = max(maxx, a[i]);
                printf("%lld\n", max(maxx - a[1], 0ll));
            }
            else if(type == 2)
            {
                int x, y;
                scanf("%lld%lld", &x, &y);
                swap(a[x], a[y]);
            }
            else if(type == 3)
            {
                int l, r, t;
                scanf("%lld%lld%lld", &l, &r, &t);
                for(int i = l; i <= r; ++i)
                    a[i] += (i - l + 1) * t;
            }
        }
    }
    else
    {
        int size = sqrt(n);
        vector<block> blks;
        for(int l = 1, r = l + size - 1; l <= n; l += size, r += size)
            blks.push_back(block(a, l, min(r, n)));
        while(m--)
        {
            int type;
            scanf("%lld", &type);
            if(type == 1)
            {
                int l, r, maxx = -INF;
                scanf("%lld%lld", &l, &r);
                for(const auto &i : blks)
                    maxx = max(maxx, i.que(l, r));
                printf("%lld\n", max(maxx - a[1], 0ll));
            }
            else if(type == 2)
            {
                int x, y;
                scanf("%lld%lld", &x, &y);
                int prex = a[x], prey = a[y];
                for(auto &i : blks) i.set(x, prey);
                for(auto &i : blks) i.set(y, prex);
            }
        }
    }
    return 0;
}