#include <cstdio>
#include <vector>
#define int long long
using namespace std;

int dp(const vector<int> &a)
{
    vector<int[2]> f;
    f[0][0] = 0, f[0][1] = a[0];
    for(int i = 1; i < a.size(); ++i)
        f[i][0] = max(f[i-1][0], f[i-1][1]);
}