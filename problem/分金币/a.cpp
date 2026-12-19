#include <cstdio>
#include <vector>
#include <numeric>
#include <algorithm>
#include <unordered_map>
using namespace std;

// struct num
// {
//     int x;
//     num(void) : x(0x3f3f3f3f) {}
//     num(int a) : x(a) {}
//     num operator + (num a) const {return x + a.x;}
//     bool operator < (num a) const {return x < a.x;}
//     num operator = (int a) {return x = a;}
// };

int main(void)
{
    int T;
    scanf("%d", &T);
    while(T--)
    {
        int n;
        scanf("%d", &n);
        vector<int> v(n);
        for(int &i : v) scanf("%d", &i);
        int m = n / 2, sum = accumulate(v.begin(), v.end(), 0), lim = sum / 2;
        vector<unordered_map<int, int>> f(m + 1);
        f[0][0] = 0;
        sort(v.begin(), v.end());
        for(int i = 0; i < m; ++i)
        {
            for(auto &pr : f[i])
            {
                int j = pr.first;
                int val = pr.second;
                for(int k : v) f[i+1][j+k] = max(f[i+1][j+k], val + k);
            }
        }
        int ans = 0x3f3f3f3f;
        for(const auto &pr : f[m])
        {
            int val = pr.second;
            if(val > lim) break;
            ans = min(ans, sum - val - val);
        }
        printf("%d\n", ans);
    }
}