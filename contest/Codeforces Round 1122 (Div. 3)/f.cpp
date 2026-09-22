#include <iostream>
#include <vector>
#include <map>
#include <algorithm>
using namespace std;
template <typename T>
using V = vector<T>;
template <typename T1, typename T2>
using P = pair<T1, T2>;
#define sz(x) (int)x.size()
#define all(x) x.begin(), x.end()

void solve(void)
{
    int n;
    cin >> n;
    V<P<int, int>> rec(n);
    for (auto &[x, y] : rec)
        cin >> x >> y;
    sort(all(rec));
    int need = 1;
    for (int pos = rec.back().first; pos >= 0; --pos)
    {
        need = need + max(0, need - y);
    }
}