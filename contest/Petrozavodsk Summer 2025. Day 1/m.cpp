#include <algorithm>
#include <array>
#include <iostream>
#include <numeric>
#include <vector>
using namespace std;
using ll = long long;

ll fast_gcd(ll a, ll b)
{
    if (a == b || b == 0) return a;
    if (a == 0 || b == 1) return b;
    if (a == 1) return 1;
    return gcd(a, b);
}

struct Node
{
    ll g;
    int ls, rs;
};

class Tree
{
    // Outer segment tree is indexed by position; inner trees by compressed value.
    int base = 1;
    vector<int> roots;
    vector<ll> maximum, values;
    vector<Node> pool;
    struct Roots
    {
        array<int, 64> ids;
        int size = 0;
        ll g = 0;
        void add(int id, const vector<Node> &pool)
        {
            if (!id) return;
            ids[size++] = id;
            g = fast_gcd(g, pool[id].g);
        }
    };

    int alloc(ll g, int ls = 0, int rs = 0)
    {
        int id = pool.size();
        pool.push_back({g, ls, rs});
        return id;
    }

    int singleton(int l, int r, int pos)
    {
        if (l == r) return alloc(values[pos]);
        int mid = (l + r) / 2;
        int ls = 0, rs = 0;
        if (pos <= mid) ls = singleton(l, mid, pos);
        else rs = singleton(mid + 1, r, pos);
        return alloc(values[pos], ls, rs);
    }

    // Preserve children: only overlapping parts need new nodes.
    int merge(int p, int q, int l, int r)
    {
        if (!p || !q) return p | q;
        if (p == q || l == r) return p;
        int mid = (l + r) / 2;
        int ls = merge(pool[p].ls, pool[q].ls, l, mid);
        int rs = merge(pool[p].rs, pool[q].rs, mid + 1, r);
        return alloc(fast_gcd(pool[p].g, pool[q].g), ls, rs);
    }

    // Traverse all query roots together, without constructing a merged tree.
    // outside is the GCD of values outside the current value interval.
    void search(const Roots &cur, int l, int r, ll outside,
                ll &prefix, ll &answer) const
    {
        if (!cur.size || fast_gcd(prefix, cur.g) == prefix) return;
        if (l == r)
        {
            answer = max(answer, values[l] + outside);
            prefix = fast_gcd(prefix, values[l]);
            return;
        }
        Roots left, right;
        for (int i = 0; i < cur.size; ++i)
        {
            const Node &o = pool[cur.ids[i]];
            left.add(o.ls, pool);
            right.add(o.rs, pool);
        }
        int mid = (l + r) / 2;
        search(left, l, mid, fast_gcd(outside, right.g), prefix, answer);
        search(right, mid + 1, r, fast_gcd(outside, left.g), prefix, answer);
    }

public:
    explicit Tree(const vector<ll> &a) : values(a)
    {
        sort(values.begin(), values.end());
        values.erase(unique(values.begin(), values.end()), values.end());
        int m = values.size();
        while (base < (int)a.size()) base <<= 1;
        roots.resize(base * 2);
        maximum.resize(base * 2);
        pool.reserve(a.size() * (__lg(m) + 2) * 2 + 1);
        pool.push_back({0, 0, 0});
        // Equal singleton trees can share all their nodes.
        vector<int> singletons(m);
        for (int i = 0; i < (int)a.size(); ++i)
        {
            int rank = lower_bound(values.begin(), values.end(), a[i]) - values.begin();
            if (!singletons[rank]) singletons[rank] = singleton(0, m - 1, rank);
            roots[base + i] = singletons[rank];
            maximum[base + i] = a[i];
        }
        for (int i = base - 1; i; --i)
        {
            roots[i] = merge(roots[i * 2], roots[i * 2 + 1], 0, m - 1);
            maximum[i] = max(maximum[i * 2], maximum[i * 2 + 1]);
        }
    }

    ll query(int l, int r) const // half-open position interval
    {
        Roots cur;
        ll mx = 0;
        for (l += base, r += base; l < r; l >>= 1, r >>= 1)
        {
            if (l & 1)
            {
                cur.add(roots[l], pool);
                mx = max(mx, maximum[l++]);
            }
            if (r & 1)
            {
                --r;
                cur.add(roots[r], pool);
                mx = max(mx, maximum[r]);
            }
        }
        ll answer = mx + cur.g, prefix = 0;
        // An effective candidate must decrease the sorted prefix GCD.
        // Each decrease at least halves a positive GCD.
        search(cur, 0, (int)values.size() - 1, 0, prefix, answer);
        return answer;
    }
};

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (!(cin >> n)) return 0;
    vector<ll> a(n);
    for (ll &x : a) cin >> x;
    Tree tree(a);
    int q;
    cin >> q;
    while (q--)
    {
        int l, r;
        cin >> l >> r;
        cout << tree.query(l - 1, r) << '\n';
    }
}
