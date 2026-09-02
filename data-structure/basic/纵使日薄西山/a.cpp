#include <iostream>
#define rep(i, l, r) for(auto i = l, i##end = r; i != i##end; ++i)
using namespace std;
const int MAXN = 1e5 + 5;

struct rg
{
    bool lm, rm;
    int val;
    rg operator + (const rg &y) const
    {return rg{lm, y.rm, val + y.val};}
    bool operator ^ (const rg &y) const
    {return rm && y.lm;}
};
struct reg
{
    int la, ra;
    rg _00, _01, _10, _11;
    void set(int a){
        la = ra = a;
        _00 = {false, false, 0};
        _01 = {false, true, 0};
        _10 = {true, false, 0};
        _11 = {true, true, a};
    }
    reg operator + (const reg &y) const
    {
        const reg &x = *this;
        if(x.ra >= y.la) return {
                x.la, y.ra,
                x._01 ^ y._10 ? x._01 + y._00 : x._01 + y._10,
                x._01 ^ y._11 ? x._01 + y._01 : x._01 + y._11,
                x._11 ^ y._10 ? x._11 + y._00 : x._11 + y._10,
                x._11 ^ y._11 ? x._11 + y._01 : x._11 + y._11
        };
        else return {
                x.la, y.ra,
                x._01 ^ y._10 ? x._00 + y._10 : x._01 + y._10,
                x._01 ^ y._11 ? x._00 + y._11 : x._01 + y._11,
                x._11 ^ y._10 ? x._10 + y._10 : x._11 + y._10,
                x._11 ^ y._11 ? x._10 + y._11 : x._11 + y._11
        };
    }
    int getval(void){return _11.val;}
};
struct node
{
    node *ls, *rs;
    int l, r;
    reg info;
    void pull(void)
    {
        if(l == r) return;
        if(l + 1 == r)
        {
            info._00 = {false, false, 0};
            info._01 = {false, true, rs->info._11.val};
            info._10 = {true, false, ls->info._11.val};
            info._11 = {true, true, max(rs->info._11.val, ls->info._11.val)};
        }
        else info = ls->info + rs->info;
    }
    reg que(int ql, int qr)
    {
        if(qr < l || r < ql) return {0,0,0,0,0,0};
        if(ql <= l && r <= qr) return info;
        return ls->que(l, r) + rs->que(l, r);
    }
    void mdfy(int x, int y)
    {
        if(x < l || r < x) return;
        if(l == r) return info.set(y), void();
        ls->mdfy(x, y), rs->mdfy(x, y), pull();
    }
    node *build(int, int);
} pool[MAXN];
node *newnd(void)
{
    static int cnt;
    return pool + cnt++;
}

int a[MAXN], n, q, x, y;

int main(void)
{
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    rep(i, 1, (cin >> n, n)) cin >> a[i];
    node *tree = newnd()->build(1, n);
    rep(i, 1, (cin >> q, q))
        cin >> x >> y,
        tree->mdfy(x, y),
        cout << tree->que(1, n).getval() << '\n';
    return 0;
}

node *node::build(int l, int r)
{
    this->l = l, this->r = r;
    if(l != r)
    {
        int m = (l + r) / 2;
        ls = newnd()->build(l, m),
        rs = newnd()->build(m+1, r);
        pull();
    }
    else info.set(a[l]);
    return this;
}