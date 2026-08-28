#include <iostream>
#include <vector>
#include <algorithm>
#define int long long
using namespace std;

struct re {int x, t;};

struct BIT
{
    vector<int> cnt, sum;
    int n, total_cnt = 0, total_sum = 0;

    BIT(int sz) : cnt(sz + 2), sum(sz + 2), n(sz) {}

    void add(int p, int dc, int ds)
    {
        total_cnt += dc;
        total_sum += ds;
        for (; p <= n; p += p & -p)
        {
            cnt[p] += dc;
            sum[p] += ds;
        }
    }

    int prefix_cnt(int p)
    {
        int r = 0;
        for (; p > 0; p -= p & -p) r += cnt[p];
        return r;
    }

    int prefix_sum(int p)
    {
        int r = 0;
        for (; p > 0; p -= p & -p) r += sum[p];
        return r;
    }
};

int ceil_div(int a, int b) {return (a + b - 1) / b;}

// Find BIT index (1-based) of first value >= v
int lower_idx(const vector<int> &uniq, int v)
{
    return lower_bound(uniq.begin(), uniq.end(), v) - uniq.begin() + 1;
}

// Find BIT index (1-based) of first value > v
int upper_idx(const vector<int> &uniq, int v)
{
    return upper_bound(uniq.begin(), uniq.end(), v) - uniq.begin() + 1;
}

signed main(void)
{
    cin.tie(0)->sync_with_stdio(0);
    int T;
    cin >> T;
    while (T--)
    {
        int n;
        cin >> n;

        vector<pair<char, int>> events(n);
        vector<int> all_x;
        for (int i = 0; i < n; ++i)
        {
            string op;
            cin >> op;
            if (op == "W")
                events[i] = {'W', 0};
            else
            {
                int x;
                cin >> x;
                events[i] = {'F', x};
                all_x.push_back(x);
            }
        }

        sort(all_x.begin(), all_x.end());
        all_x.erase(unique(all_x.begin(), all_x.end()), all_x.end());
        int M = all_x.size();

        BIT bit(M);
        int workcnt = 0, prev = 0, ans = 0;
        vector<re> cur;

        for (int idx = 0; idx <= n; ++idx)
        {
            int t = idx + 1;
            char op;
            int x = 0;
            if (idx < n)
                tie(op, x) = events[idx];
            else
                op = 'W';

            if (op == 'W')
            {
                int L = t - prev;

                if (workcnt > 0)
                {
                    vector<int> cur_val;
                    for (auto [xi, ti] : cur)
                        cur_val.push_back(xi * (t - ti));
                    sort(cur_val.rbegin(), cur_val.rend());

                    vector<int> cur_pref(cur_val.size() + 1);
                    for (int i = 0; i < (int)cur_val.size(); ++i)
                        cur_pref[i + 1] = cur_pref[i] + cur_val[i];

                    auto cnt_ge_cur = [&](int T) -> int {
                        auto it = upper_bound(cur_val.begin(), cur_val.end(), T, greater<int>());
                        return (long long)(it - cur_val.begin());
                    };

                    auto sum_gt_cur = [&](int T) -> int {
                        return cur_pref[cnt_ge_cur(T + 1)];
                    };

                    auto cnt_ge_old = [&](int T) -> int {
                        int v = ceil_div(T, L);
                        int p = lower_idx(all_x, v);
                        if (p > M) return 0;
                        return bit.total_cnt - bit.prefix_cnt(p - 1);
                    };

                    auto cnt_ge = [&](int T) -> int {
                        return cnt_ge_old(T) + cnt_ge_cur(T);
                    };

                    int lo = 0, hi = (int)1e7 * L;
                    while (lo < hi)
                    {
                        int mid = (lo + hi + 1) / 2;
                        if (cnt_ge(mid) >= workcnt)
                            lo = mid;
                        else
                            hi = mid - 1;
                    }
                    int Tstar = lo;

                    // sum_gt_old: sum of L * xi for xi > Tstar/L
                    int p_gt = upper_idx(all_x, Tstar / L);
                    int sum_gt_old = 0, cnt_gt_old = 0;
                    if (p_gt <= M)
                    {
                        cnt_gt_old = bit.total_cnt - bit.prefix_cnt(p_gt - 1);
                        sum_gt_old = L * (bit.total_sum - bit.prefix_sum(p_gt - 1));
                    }

                    int sum_gt = sum_gt_old + sum_gt_cur(Tstar);
                    int cnt_gt = cnt_gt_old + cnt_ge_cur(Tstar + 1);

                    ans += sum_gt + (workcnt - cnt_gt) * Tstar;
                }

                ++workcnt;
                for (auto [xi, _] : cur)
                {
                    int p = lower_idx(all_x, xi);
                    bit.add(p, 1, xi);
                }
                cur.clear();
                prev = t;
            }
            else
            {
                cur.push_back(re{x, t});
            }
        }
        cout << ans << '\n';
    }
}
