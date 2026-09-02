#include <cstdio>
#define int long long
const int MAXN = 1e5 + 114;
int a[MAXN], c[MAXN];
int n, m;

struct node
{
    node *ls, *rs;
    int l, r;
    int sum, tag;
    node(int L, int R)
    {
        l = L, r = R, sum = 0, tag = 0;
        if(l == r) ls = rs = nullptr;
        else
        {
            int m = (l + r) / 2;
            ls = new node(l, m);
            rs = new node(m+1, r);
        }
    }
    void f(int k){sum += k * (r - l + 1);}
    void push(void)
    {
        if(l == r) return;
        if(tag)
        {
            ls->tag += tag, rs->tag += tag;
            ls->f(tag), rs->f(tag);
            tag = 0;
        }
    }
    void pull(void)
    {
        sum = ls->sum + rs->sum;
    }
    int que(int L, int R)
    {
        if(R < l || r < L) return 0;
        if(L <= l && r <= R) return sum;
        push();
        return ls->que(L, R) + rs->que(L, R);
    }
    void mdfy(int L, int R, int k)
    {
        if(R < l || r < L) return;
        if(L <= l && r <= R) return f(k), void();
        push();
        ls->mdfy(L, R, k), rs->mdfy(L, R, k);
        pull();
    }
};

signed main(void)
{
    freopen("P1438_2.in", "r", stdin);
    scanf("%lld%lld", &n, &m);
    for(int i = 1; i <= n; i++) scanf("%lld", &a[i]);
    node *tree = new node(1, n);
    for(int i = 1; i <= m; i++)
    {
        int opt;
        scanf("%lld", &opt);
        if(opt == 1)
        {
            int l, r, K, D;
            scanf("%lld%lld%lld%lld", &l, &r, &K, &D);
            tree->mdfy(l, l, K);
            if(l < r)
            {
                tree->mdfy(l+1, r, D);
                tree->mdfy(r+1, r+1, -(K + D * (r-l)));
            }
        }
        else
        {
            int p;
            scanf("%lld", &p);
            printf("%lld\n", a[p] + tree->que(1, p));
        }
    }
    return 0;
}