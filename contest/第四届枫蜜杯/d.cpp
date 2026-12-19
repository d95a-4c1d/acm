#include <iostream>
#include <deque>
#include <vector>
#include <algorithm>
using namespace std;

const int INF = 0x3f3f3f3f;

template <typename T>
using V = vector<T>;

template <typename T1, typename T2>
using P = pair<T1, T2>;

struct Checker
{
    int n, s;
    V<int> sum;
    Checker(int n_, int s_, const V<int> &a)
        : n(n_), s((s_ + 99) / 100), sum(n + 1)
    {
        for (int i = 1; i <= n; ++i)
            sum[i] = sum[i - 1] + a[i];
    }

    struct State
    {
        const V<int> &sum, &f;
        const int &k;
    };

    struct Max : State
    {
        int j = 0, mx = 0;
        int update(int i)
        {
            while (sum[i] - sum[j + 1] >= k)
                mx = max(mx, f[j++]);
            return min(k, sum[i] - sum[j]) + mx;
        }
    };

    struct Mono : State
    {
        int j = 0;
        deque<P<int, int>> q;
        int update(int i)
        {
            int curr = f[i - 1] - sum[i];
            while (!q.empty() && q.back().first < curr)
                q.pop_back();
            q.push_back({curr, i});
            while (sum[i] - sum[j] > k)
                ++j;
            while (!q.empty() && q.front().second < j)
                q.pop_front();
            return q.front().first + sum[i];
        }
    };

    bool operator()(int k)
    {
        V<int> f(n + 1, -INF);
        Max mx{sum, f, k};
        Mono mn{sum, f, k};
        int ans = -INF;
        for (int i = 1; i <= n; ++i)
        {
            f[i] = max(f[i], mx.update(i));
            f[i] = max(f[i], mn.update(i));
            ans = max(ans, f[i]);
        }
        return ans >= s;
    }
};

int main(void)
{
    int n, m, s;
    cin >> n >> m >> s;
    V<int> a(n + 1);
    int sum = 0;
    for (int i = 1; i <= n; ++i)
    {
        string s;
        cin >> s;
        for (int j = 0; j < m; ++j)
            a[i] += s[j] - '0';
        sum += a[i];
    }
    if (sum * 100 < s)
        return cout << "-1" << '\n', 0;
    Checker check(n, s, a);
    int l = 1, r = sum;
    while (l < r)
    {
        int mid = (l + r) / 2;
        if (check(mid))
            r = mid;
        else
            l = mid + 1;
    }
    cout << l << '\n';
}