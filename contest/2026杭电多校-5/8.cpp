#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct re
{
    int x, y, id;

    friend bool operator<(const re &lhs, const re &rhs)
    {
        auto [l1, r1, id1] = lhs;
        auto [l2, r2, id2] = rhs;
        if (l1 != l2)
            return l1 > l2;
        if (r1 != r2)
            return r1 < r2;
        return id1 < id2;
    }
};

struct CDQ
{
    using Iter = vector<re>::iterator;
    vector<re> tmp, a;
    vector<int> ans;

    void cdq(Iter begin, Iter end)
    {
        int len = end - begin;
        if (len < 2)
            return;
        Iter mid = begin + len / 2;
        cdq(begin, mid), cdq(mid, end);
        Iter l = begin, r = mid, p = tmp.begin();
        int maxx = 0;
        while (r != end)
        {
            while (l != mid && l->y <= r->y)
            {
                if (l->id == 0)
                    maxx = max(maxx, l->y - l->x + 1);
                *p++ = *l++;
            }
            if (r->id != 0)
                ans[r->id] = max(ans[r->id], maxx);
            *p++ = *r++;
        }
        while (l != mid)
            *p++ = *l++;
        copy(tmp.begin(), p, begin);
    }

    void run(void)
    {
        sort(a.begin(), a.end());
        cdq(a.begin(), a.end());
    }

    CDQ(vector<re> a, int q) : tmp(a.size()), a(a), ans(q + 1) {}
};

int main(void)
{
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    int T;
    cin >> T;
    while (T--)
    {
        int n, q;
        cin >> n >> q;
        vector<re> a(n + q);
        for (int i = 0; i < n + q; ++i)
        {
            auto &[x, y, id] = a[i];
            cin >> x >> y;
            id = i < n ? 0 : i - n + 1;
        }
        CDQ cdq(a, q);
        cdq.run();
        for (int i = 1; i <= q; ++i)
            cout << cdq.ans[i] << '\n';
    }
}