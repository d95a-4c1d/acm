#include <cstdio>
#include <vector>
typedef long long ll;
const int MAXN = 2e6+114;
ll a[MAXN], n, d;
ll l, x;
ll max(ll a, ll b){ return a > b ? a : b;}

std::vector<ll> q;
int dp[MAXN];
int main(void)
{
    scanf("%lld%lld", &n, &d);
    for(int i = 1; i <= n; i++) scanf("%lld", &a[i]);
    
    // 1 -> n
    for(int i = 1; i <= n; i++)
    {
        if(q.empty()) q.push_back(a[i]);
        else
        {
            auto it = std::lower_bound(q.begin(), q.end(), a[i]);
            if(it == q.end()) q.push_back(a[i]);
            else *it = a[i];
            ;
        }
    }
}