#include <cstdio>

struct block
{
    int cnt1, len;
    void fill(int x)
    {
        if(x) cnt1 = len;
        else cnt1 = 0;
    }
    block operator + (const block &x)
    {
        block ans;
        ans.len = len + x.len;
        ans.cnt1 = cnt1 + x.cnt1;
        return ans;
    }
};

struct node
{
    node *ls, *rs;
    int l, r;
    block v;
    int tag; // -1: none; 0: fill 0; 1: fill 1.

    node(int l, int r, int k);
    void sort(int L, int R, int op);
    void mdfy(int L, int R, int k);
    int que(int L, int R);

private:
    void push(void);
    void pull(void);
    void f(int x);
};

const int MAXN = 1e5 + 114;
int a[MAXN], n, m, pos;
struct query {int op, l, r;} q[MAXN];

bool check(int k)
{
    //printf("%d: ", k);
    node *tree = new node(1, n, k);
    for(int i = 1; i <= m; i++) tree->sort(q[i].l, q[i].r, q[i].op);
    //printf("\n");
    return tree->que(pos, pos);
}

int main(void)
{
    scanf("%d%d", &n, &m);
    for(int i = 1; i <= n; i++) scanf("%d", &a[i]);
    for(int i = 1; i <= m; i++){
        int op, l, r;
        scanf("%d%d%d", &op, &l, &r);
        q[i] = {op, l, r};}
    scanf("%d", &pos);
    int l = 1, r = n, ans = 1;
    while(l < r){
        int m = (l + r) / 2;
        check(m) ? ans = m, l = m + 1 : r = m;}
    return printf("%d", ans), 0;
}

node::node(int l, int r, int k)
{
    this->l = l, this->r = r;
    tag = -1;
    if(l == r)
    {
        ls = rs = nullptr;
        v.len = 1;
        v.cnt1 = a[l] >= k ? 1 : 0;
        //printf("%d ", v.cnt1);
        return;
    }
    int m = (l + r) / 2;
    ls = new node(l, m, k);
    rs = new node(m+1, r, k);
    pull();
}

void node::sort(int L, int R, int op)
{
    int len1 = que(L, R);
    if(op) mdfy(L, L + len1 - 1, 1), mdfy(L + len1, R, 0);
    else   mdfy(L, R - len1, 0), mdfy(R - len1 + 1, R, 1);
}

void node::mdfy(int L, int R, int k)
{
    if(R < l || r < L) return;
    if(L <= l && r <= R)
    {
        tag = k;
        f(k);
        return;
    }
    push();
    ls->mdfy(L, R, k), rs->mdfy(L, R, k);
    pull();
}

int node::que(int L, int R)
{
    if(R < l || r < L) return 0;
    if(L <= l && r <= R) return v.cnt1;
    push();
    return ls->que(L, R) + rs->que(L, R);
}

void node::push(void)
{
    if(tag != -1)
    {
        ls->tag = rs->tag = tag;
        ls->f(tag), rs->f(tag);
        tag = -1;
    }
}

void node::pull(void)
{
    v = ls->v + rs->v;
}
void node::f(int x)
{
    if(x) v.cnt1 = v.len;
    else v.cnt1 = 0;
}