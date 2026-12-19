#include <iostream>
#include <vector>
#include <map>
#include <unordered_map>
using namespace std;

const int MAXN = 1e3 + 5;
const int INF = 0x3f3f3f3f;

struct re{int x = INF;};

int main(void)
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr), cout.tie(nullptr);
    int T; cin >> T;
    while(T--)
    {
        int n; cin >> n;
        vector<unordered_map<int, re>> f(n);
        vector<int> a(n);
        for(int &i : a) cin >> i;
        for(int k = 0; k <= n * 10; ++k)
            f[0][a[0] + k].x = k;
        for(int i = 0; i < n - 1; ++i)
            for(const auto &pr : f[i])
            {
                int j = pr.first, val = pr.second.x;
                for(int k = 0; k <= n * 50; ++k)
                {
                    re &nxt = f[i+1][j ^ (a[i+1]+k)];
                    if(val + k < nxt.x) nxt.x = val + k;
                }
            }
        printf("%d\n", f[n-1][0].x);
    }
}