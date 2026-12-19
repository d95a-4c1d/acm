#include <bits/stdc++.h>
using namespace std;

long long n, a[200005] = {0}, b[200005] = {0}, flag = 1, dp[200005];
vector<long long> e[200005];
bool dfs(long long x, long long w)
{
    if (a[x] < w)
        return false;
    for (auto k : e[x])
    {
        if (a[k] - w < 0)
        {
            if (dfs(k, abs(0 - (a[k] - w)) + w))
            { // 这里是指上级节点如果有w个操作压下来，自己无法消化完就先用自己可以消化的部分吃掉，剩下的就就压榨子节点，同时因为父子同属于一个子树所以这些操作需要两者一起承担
                continue;
            }
            else
            {
                return false;
            }
        }
        if (a[k] - w >= 0)
        {
            if (dfs(k, w))
            {
                continue;
            }
            else
            {
                return false;
            }
        }
    }
    return true;
}

bool cheak(int u)
{
    if (dfs(1, u))
    {
        return true;
    }
    else
    {
        return false;
    }
}
int main()
{
    long long tt, n;
    cin >> tt;
    while (tt--)
    {
        cin >> n;
        flag = 1;
        for (long long i = 1; i <= n; ++i)
        {
            cin >> a[i];
            e[i].clear();
        }
        b[1] = 1;
        for (long long i = 2; i <= n; ++i)
        {
            cin >> b[i];
            if (b[i] != 1)
                flag = 0;
            e[b[i]].push_back(i);
        }
        if (flag == 1)
        { // Star 图
            long long minn = 1e9;
            for (long long i = 2; i <= n; ++i)
            {
                minn = min(a[i], minn);
            }
            cout << a[1] + minn << endl;
            continue;
        } // 过了10分的点
        else
        {
            long long l = 0, r = 1e9 + 14;
            long long ans = r;
            while (l <= r)
            {
                long long mid = l + (r - l) / 2;
                if (cheak(mid))
                {
                    ans = mid;
                    l = mid + 1;
                }
                else
                {
                    r = mid - 1;
                    ;
                }
            }
            cout << ans << endl;
        }
    }
    return 0;
}