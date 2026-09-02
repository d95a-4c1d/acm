#include <assert.h>
#include <cstdio>
#include <cmath>
#include <vector>
#include <algorithm>
using namespace std;

struct trarr
{
    vector<int> c;
    int total = 0;

    trarr(int l, int r) : c(r - l + 2) {}

    int lowbit(int x) {return x & -x;}

    void add(int i, int k)
    {
        while (i < (int)c.size())
            c[i] += k, i += lowbit(i);
        total += k;
    }

    int sum(int i)
    {
        int ans = 0;
        while(i > 0)
            ans += c[i], i -= lowbit(i);
        return ans;
    }
};

struct moque
{
    const vector<int> &a;
    trarr v;
    int ans = 0;
    
    moque(const vector<int> &pa) : a(pa), v(1, a.size()) {}

    void movel(int i, int k)
    {
        ans += v.sum(a[i] - 1) * k;
        v.add(a[i], k);
    }

    void mover(int i, int k)
    {
        ans += (v.total - v.sum(a[i])) * k;
        v.add(a[i], k);
    }
};

struct que {int id, l, r;};

int main(void)
{
    int n, m;
    scanf("%d%d", &n, &m);
    vector<int> a(n + 1);
    for (int i = 1; i <= n; ++i) scanf("%d", &a[i]);
    vector<int> b = vector<int>(a.begin() + 1, a.end());
    sort(b.begin(), b.end()), b.erase(unique(b.begin(), b.end()), b.end());
    for(int &i : a) i = lower_bound(b.begin(), b.end(), i) - b.begin() + 1;
    vector<que> q(m);
    for (int i = 0; i < m; ++i)
    {
        int l, r;
        scanf("%d%d", &l, &r);
        q[i] = que{i, l, r};
    }

    int sz = sqrt(n);
    sort(q.begin(), q.end(),
        [sz](const que &a, const que &b) {
            if ((a.l / sz) != (b.l / sz)) return a.l < b.l;
            else return a.r < b.r;
    });

    vector<int> ans(m);
    int l = 1, r = 0;
    moque mo(a);
    for (int i = 0; i < m; ++i)
    {
        while (r < q[i].r) mo.mover(++r, 1);
        while (l > q[i].l) mo.movel(--l, 1);
        while (r > q[i].r) mo.mover(r--, -1);
        while (l < q[i].l) mo.movel(l++, -1);
        ans[q[i].id] = mo.ans;
    }

    for (int i : ans) printf("%d\n", i);

    return 0;
}