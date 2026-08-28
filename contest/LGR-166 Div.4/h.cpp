#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
#define int long long

signed main(void)
{
    int n, Q;
    scanf("%lld%lld", &n, &Q);
    vector<int> x(n);
    for(int &i : x)
    {
        int a, b, c;
        scanf("%lldx%lld=%lld", &a, &b, &c);
        i = (c - b) / a;
    }
    sort(x.begin(), x.end());
    x.erase(unique(x.begin(), x.end()), x.end());
    while(Q--)
    {
        int L, R;
        scanf("%lld%lld", &L, &R);
        auto lx = lower_bound(x.begin(), x.end(), L);
        auto rx = lower_bound(x.begin(), x.end(), R + 1);
        printf("%d\n", (signed)(rx - lx));
    }
    return 0;
}