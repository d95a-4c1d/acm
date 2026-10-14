#include <iostream>
#include <vector>
using namespace std;
template <typename T>
using V = vector<T>;
#define sz(x) (int)x.size()

int main(void)
{
    int T;
    cin >> T;
    while (T--)
    {
        int n;
        cin >> n;
        V<int> stk, bac(n + 1);
        string ops;
        cin >> ops;
        for (int i = 1; i <= n; ++i)
        {
            int op = ops[i - 1] - '0';
            if (op == 1)
                stk.push_back(i);
            else if (op == 2)
            {
                if (!stk.empty())
                    bac[stk.back()] = 1, stk.pop_back();
                else
                    bac[i] = 1;
            }
            else
                bac[i] = 1;
        }
        V<int> ans;
        for (int i = 1; i <= n; ++i)
            if (!bac[i])
                ans.push_back(i);
        cout << sz(ans) << '\n';
        for (int i = 0; i < sz(ans); ++i)
            cout << ans[i] << ' ';
        cout << '\n';
    }
}