#include <iostream>
#include <vector>
using namespace std;

int get_nxt(int n, int x)
{
    return n / (n / x) + 1;
}

int main(void)
{
    int q;
    cin >> q;
    for (int i = 1; i <= q; ++i)
    {
        int l, r, k;
        cin >> l >> r >> k, --l;
        if (l == 0)
        {
            cout << r + k << '\n';
            continue;
        }
        int x = 1, cnt = 0;
        while (cnt < k)
        {
            if (x > l)
            {
                x = r + k - cnt + 1;
                break;
            }
            int nxt = min(get_nxt(l, x), get_nxt(r, x));
            if (l / x == r / x)
            {
                nxt = min(nxt, x + k - cnt);
                cnt += nxt - x; 
            }
            x = nxt;
        }
        cout << x - 1 << '\n';
    }
}