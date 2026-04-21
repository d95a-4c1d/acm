#include <iostream>
#include <vector>
#include <utility>
using namespace std;

struct sgt
{
private:
    struct re
    {
        int val = 0, cnt = 0;
        friend bool operator<(const re &lhs, const re &rhs)
        {
            return lhs.cnt != rhs.cnt ? lhs.cnt < rhs.cnt : lhs.val > rhs.val;
        } 
    };
    int n;
    vector<int> sum;
    vector<re> mx;

    #define ls o << 1 | 0
    #define rs o << 1 | 1

    void pull(int o)
    {
        sum[o] = sum[ls] + sum[rs];
        mx[o] = max(mx[ls], mx[rs]);
    }

    void add(int o, int l, int r, int i, int k)
    {
        if (i < l || r < i)
            return;
        if (l == r)
            return sum[o] += k, mx[o] = re{i, sum[o]}, void();
        int mid = (l + r) / 2;
        add(ls, l, mid, i, k), add(rs, mid + 1, r, i, k);
        pull(o);
    }

public:

    void add(int i, int k)
    {
        add(1, 1, n, i, k);
    }

    int qry(void)
    {
        return mx[1].val;
    }

    sgt(int n) : n(n), sum(4 * n), mx(4 * n) {}

    #undef ls
    #undef rs
};

int main(void)
{
    int n, q;
    cin >> n >> q;
    vector<int> a(n + 1);
    sgt t(1e5 + 5);
    for (int i = 1; i <= n; ++i)
        cin >> a[i], t.add(a[i], 1);
    for (int i = 0; i < q; ++i)
    {
        int x, y;
        cin >> x >> y;
        t.add(a[x], -1), t.add(y, 1);
        a[x] = y;
        cout << t.qry() << '\n';
    }
    return 0;
}