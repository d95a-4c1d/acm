#include <cmath>
#include <cstdio>
#include <vector>
#include <unordered_map>
#include <algorithm>
#define int long long
using namespace std;

const int P = 1e9 + 7;

const int SQRTN = 1e6 + 5;

vector<int> pri;
vector<bool> vis(SQRTN);
void genpri(int n = SQRTN)
{
    for(int i = 2; i < n; ++i)
    {
        if(!vis[i]) pri.push_back(i);
        for(int p : pri)
        {
            if(p * i >= n) break;
            vis[p * i] = true;
            if(i % p == 0) break;
        }
    }
}


int encode(int x)
{
    int tmp = 1, res = 0;
    for(int p : pri)
    {
        if(x == 1) break;
        int cnt = 0;
        while(x % p == 0) ++cnt, x /= p;
        res += (cnt % 3) * tmp % P;
        res %= P;
        tmp *= 3, tmp %= P;
    }
    return res;
}
int _encode(int x)
{
    int tmp = 1, res = 0;
    for(int p : pri)
    {
        if(x == 1 || x < p) break;
        int cnt = 0;
        while(x % p == 0)
            ++cnt, x /= p;
        res += (3 - (cnt % 3)) % 3 * tmp % P;
        res %= P;
        tmp *= 3, tmp %= P;
    }
    return res;
}


signed main(void)
{
    // freopen("cal.in", "r", stdin);
    // freopen("cal.out", "w", stdout);
    genpri();
    int n;
    scanf("%lld", &n);
    vector<int> a(n);
    vector<bool> b(n);
    int lim = 0;
    for(int &i : a) scanf("%lld", &i);
    unordered_map<int, int> bac, f;
    int ans = 0;
    for(int i : a)
    {
        int id = encode(i);
        int _id = _encode(i);
        // printf("%lld %lld %lld\n", i, id, _id);
        f[id] = _id;
        f[_id] = id;
        ++bac[id];
    }
    for(auto pr : f)
        ans += max(bac[pr.first], bac[pr.second]);
    printf("%lld\n", ans / 2);
    return 0;
}
/*
5
27 8 6 36 5
*/