#include <iostream>
#include <vector>
#include <cstring>
#include <set>
#include <queue>
#define sz(x) ((int)x.size())
#define rep(i, be, ed) for (int i = be, i##e = ed; i < i##e; ++i)
using namespace std;
using ll = long long;
using vi = vector<int>;
const ll INF = 0x3f3f3f3f3f3f3f3f;

class Solution
{
    int high(int x)
    {
        int ans = -1;
        while (x)
            x >>= 1, ++ans;
        return ans;
    }

    struct 

public:
    void solve()
    {
        int n, N;
        cin >> n;
        N = (1 << n) - 1;
        vector<set<int>> bac(n);
        string s;
        cin >> s;
        for (int i = 0; i < s.size(); ++i)
            if (s[i] == 1)
                bac[high(i)].insert(i);

        vector<int> ans(N + 1);
                
        for (int top = 19; top >= 0; --top)
        {
            if (bac[top].empty())
                continue;

            int z = *bac[top].rbegin();
            
            for (int mask = 1 << 19, i = 19; i >= 0; --i, mask >>= 1)
            {
                if ((mask & z) == 0 || bac[i].empty())
                    continue;

                int y = *bac[i].rbegin();
                int x = y ^ z;
                if (x > y)
                    swap(x, y);
                ans[x] = y;
            }
        }
    }
};


int main(void)
{
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    int T;
    cin >> T;
    while (T--)
    {
        Solution s;
        s.solve();
    }
}