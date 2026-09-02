#include <cstdio>
#include <cassert>
#include <tuple>
#include <vector>
#include <deque>
#include <algorithm>
using namespace std;

// const int MAXN = 2e5 + 5;
const int INF = 2e9 + 114514;

struct Edge
{
    int to;
    int col;

    bool operator < (const Edge &rhs) const
    {
        return col < rhs.col;
    }
};
typedef vector<vector<Edge>> eet;

struct SizeCalculator
{
    const eet &e;
    const vector<bool> &vis;
    vector<int> &size;

    int root;

    void dfs(int u, int p)
    {
        size[u] = 1;
        for (auto [v, c] : e[u])
            if (!vis[v] && v != p)
            {
                dfs(v, u);
                size[u] += size[v];
            }
    }

    void calc(int root)
    {
        dfs(root, root);
    }

    SizeCalculator(
        const eet &e,
        const vector<bool> &vis,
        vector<int> &size
    )
    : e(e)
    , vis(vis)
    , size(size) {}
};

struct CentoridCalculator
{
    const eet &e;
    const vector<bool> &vis;
    
    vector<int> size;
    SizeCalculator sc;

    int total_size;
    
    int ans;

    void dfs(int u, int p)
    {
        if (vis[u])
            return;

        int max_size = total_size - size[u];

        for (auto [v, c] : e[u])
            if (!vis[v] && v != p && size[v] > max_size)
                max_size = size[v];
        
        if (max_size <= total_size / 2)
            return ans = u, void();

        for (auto [v, c] : e[u])
            if (!vis[v] && v != p)
                dfs(v, u);
    }

    int calc(int root)
    {
        sc.calc(root);
        total_size = size[root];
        return dfs(root, root), ans;
    }

    CentoridCalculator(
        const eet &e,
        const vector<bool> &vis
    )
    : e(e)
    , vis(vis)
    , size(e.size())
    , sc(e, vis, size) {}                                                                                                           
};

struct SegTree
{
    struct Node
    {
        int val;
        Node *ls, *rs;

        void pull(void)
        {
            val = -INF;
            if (ls != nullptr)
                val = ls->val;
            if (rs != nullptr && rs->val > val)
                val = rs->val;
        }

        static struct Factory_t
        {
            deque<Node> pool;

            Node *make(Node *ls, Node *rs)
            {
                pool.push_back(Node{-INF, ls, rs});
                pool.back().pull();
                return &pool.back();
            }
        } Factory;
        

        Node() = delete;
    };

    int n;

    Node *root;

    void modify(int qi, int k)
    {
        mdf(root, qi, k, 1, n);
    }
    
    int query(int ql, int qr)
    {
        return qry(root, ql, qr, 1, n);
    }

    void merge(SegTree &t)
    {
        mygr(root, t.root, 1, n);
    }

    SegTree(int n)
    : n(n)
    , root(nullptr) { }

private:
    int qry(const Node *o, int ql, int qr, int nl, int nr)
    {
        if (o == nullptr || qr < nl || nr < ql)
            return -INF;
        
        if (ql <= nl && nr <= qr)
            return o->val;
        
        int mid = (nl + nr) / 2;
        return max(qry(o->ls, ql, qr, nl, mid), qry(o->rs, ql, qr, mid + 1, nr));
    }

    void mdf(Node *&o, int qi, int k, int nl, int nr)
    {
        if (o == nullptr)
            o = Node::Factory.make(nullptr, nullptr);

        if (nl == nr)
            return o->val = max(o->val, k), void();
        
        int mid = (nl + nr) / 2;
        if (qi <= mid)
            mdf(o->ls, qi, k, nl, mid);
        else
            mdf(o->rs, qi, k, mid + 1, nr);
        o->pull();
    }
    
    void mygr(Node *&o, Node *&x, int nl, int nr)
    {
        if (o != nullptr && x != nullptr)
        {
            o->val = max(o->val, x->val);
            int mid = (nl + nr) / 2;
            mygr(o->ls, x->ls, nl, mid);
            mygr(o->rs, x->rs, mid + 1, nr);
        }
        else if (o == nullptr)
            o = x;

        x = nullptr;
    }
};

SegTree::Node::Factory_t SegTree::Node::Factory;

struct AnswerCalculator
{
    eet &e;
    const vector<int> &w; // weight of color
    const vector<bool> &vis;
    int n, l, r;

    int ans;
    SegTree multicolor;
    SegTree unicolor;
    SegTree curr;

    void dfs(int u, int p, int sum, int dist, int last_col, int init_col)
    {
        if (dist > r)
            return;

        int ql = max(0, l - dist), qr = r - dist;
        ans = max(ans, multicolor.query(ql, qr) + sum);
        ans = max(ans, unicolor.query(ql, qr) + sum - w[init_col]);
        if (l <= dist && dist <= r)
            ans = max(ans, sum);

        curr.modify(dist, sum);

        for (auto [v, c] : e[u])
            if (!vis[v] && v != p)
                dfs(v, u, sum + (c == last_col ? 0 : w[c]), dist + 1, c, init_col);
    }

    int calc(int root)
    {
        int prev_col = -1;
        for (auto [v, c] : e[root])
            if (!vis[v])
            {
                unicolor.merge(curr);
                if (c != prev_col)
                    multicolor.merge(unicolor);
                prev_col = c;
                dfs(v, root, w[c], 1, c, c);
            }
        
        multicolor.root = nullptr;
        unicolor.root = nullptr;
        curr.root = nullptr;

        SegTree::Node::Factory.pool.clear();

        return ans;
    }

    AnswerCalculator(
        eet &e,
        const vector<int> &w,
        const vector<bool> &vis,
        int l,
        int r
    )
    : e(e)
    , w(w)
    , vis(vis)
    , n(e.size() - 1)
    , l(l)
    , r(r)
    , ans(-INF)
    , multicolor(n)
    , unicolor(n)
    , curr(n)
    {
        for (auto &ve : e)
            sort(ve.begin(), ve.end());
    }
};

struct DFZ
{
    eet e;
    const vector<int> &w;
    
    int n;
    vector<bool> vis;

    CentoridCalculator cc;
    AnswerCalculator ac;

    int ans;

    void dfs(int u)
    {
        int root = cc.calc(u);
        ans = max(ans, ac.calc(root));
        vis[root] = true;
        for (auto [v, c] : e[root])
            if (!vis[v])
                dfs(v);
    }

    int calc(void)
    {
        return dfs(1), ans;
    }

    DFZ(eet e, const vector<int> w, int l, int r)
    : e(e)
    , w(w)
    , n(e.size() - 1)
    , vis(n + 1)
    , cc(e, vis)
    , ac(e, w, vis, l, r)
    , ans(-INF) {}
};

tuple<int, int, vector<int>, eet> input(void)
{
    int n, m, l, r;
    scanf("%d%d%d%d", &n, &m, &l, &r);

    vector<int> w(m + 1);
    for (int i = 1; i <= m; ++i)
        scanf("%d", &w[i]);

    eet e(n + 1);
    for (int i = 2, u, v, c; i <= n; ++i)
    {
        scanf("%d%d%d", &u, &v, &c);
        e[u].push_back(Edge{v, c});
        e[v].push_back(Edge{u, c});
    }
    
    return make_tuple(l, r, w, e);
}

int main(void)
{
    auto [l, r, w, e] = input();
    printf("%d\n", DFZ(move(e), w, l, r).calc());
    return 0;
}