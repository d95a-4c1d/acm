#include <iostream>
#include <algorithm>
#include <vector>
#define rep(i, l, r) for(int i = l, i##e = r; i <= i##e; ++i)
using namespace std;

int tidyment(vector<int> v)
{
    int n = v.size() - 1, ans = 0;
    rep(i, 0, n)
        rep(j, i+1, n)
            rep(k, j+1, n)
                if(v[i] < v[j] && v[j] < v[k])
                    ++ans;
    return ans;
}

int a[45], n;
vector<int> curr;
int best = 0x3f3f3f3f;
void dfs(int l, int r)
{
    if(l == r)
    {
        curr.push_back(a[l]);
        best = min(best, tidyment(curr));
        curr.pop_back();
        return;
    }
    curr.push_back(a[l++]);
    dfs(l, r);
    --l, curr.pop_back();
    curr.push_back(a[r--]);
    dfs(l, r);
    ++r, curr.pop_back();
}

int main(void)
{
    rep(i, 1, (cin >> n, n)) cin >> a[i];
    if(n > 40) return cout << 0, 0;
    dfs(1, n);
    return cout << best, 0;
}