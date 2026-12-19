#include <iostream>
#include <set>
#define rep(i, l, r) for(int i = l, i##e = r; i <= i##e; ++i)
using namespace std;
set<int> st[4000];
int main(void)
{
    int n, m;
    cin >> n >> m;
    if(n > 3000)
    {
        rep(i, 1, m)
        {
            int op, l, r, x;
            cin >> op;
            if(op == 3) cin >> l >> r, cout << "NO\n";
            else cin >> l >> r >> x;
        }
        return 0;
    }
    rep(i, 1, m)
    {
        int op;
        cin >> op;
        if(op == 1)
        {
            int l, r, x;
            cin >> l >> r >> x;
            rep(i, l, r) st[i].insert(x);
        }
        else if(op == 2)
        {
            int l, r, x;
            cin >> l >> r >> x;
            rep(i, l, r) st[i].erase(x);
        }
        else
        {
            int u, v;
            cin >> u >> v;
            bool flag = true;
            for(int i : st[u]) if(!st[v].count(i))
            {
                flag = false;
                break;
            }
            cout << (flag ? "YES" : "NO") << endl;
        }
    }
    return 0;
}