#include <cstdio>
#include <algorithm>
#include <vector>
#include <functional>
#define int long long
/*
v[i][j] = (min(n-d+1, i)-max(1, i-d+1) + 1) * 
*/
const int p = 998244353;

int n, m, k, d;
int max(int a, int b){return a > b ? a : b;}
int min(int a, int b){return a < b ? a : b;}
int pow(int x, int k)
{
    int ans = 1;
    while(k)
    {
        if(k&1) ans = (x * ans) % p;
        x = (x * x) % p;
        k >>= 1;
    }
    return ans;
}
int niyuan(int x){return pow(x, p - 2);}
int getval(int i, int j)
{
    return ((min(n-d+1, i) - max(1, i-d+1) + 1)) * ((min(m-d+1, j) - max(1, j-d+1) + 1));
}

signed main(void)
{
    scanf("%d%d%d%d", &n, &m, &k, &d);
    if(d == 1)
    {
        int sum = k;
        int fenmu = n * m % p;
        return printf("%d", sum * niyuan(fenmu) % p), 0;
    }
    if(k == 1)
    {
        int sum = min(d, n - d + 1) * min(d, m - d + 1);
        int fenmu =  (n - d + 1) * (m - d + 1) % p;
        return printf("%d", sum * niyuan(fenmu) % p), 0;
    }
    std::vector<int> v;
    for(int i = 1; i <= n; printf("\n"), i++)
        for(int j = 1; j <= m; j++)
            v.push_back(getval(i, j)), printf("%4d", getval(i, j));
    std::sort(v.begin(), v.end(), std::greater<int>());
    int sum = 0;
    for(int i = 0; i < k; i++) sum += v[i];
    int fenmu =  (n - d + 1) * (m - d + 1) % p;
    return printf("%d", sum * niyuan(fenmu) % p), 0;
}