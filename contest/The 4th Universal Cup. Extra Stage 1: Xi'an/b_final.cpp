#include <iostream>
#include <algorithm>
#include <string>
#include <vector>
#include <cstring>
using namespace std;

int main(void)
{
    ios::sync_with_stdio(false);
    cin.tie(0);

    int T;
    cin >> T;
    while (T--)
    {
        int n;
        cin >> n;
        vector<char> s(n + 2, '$');
        for (int i = 1; i <= n; ++i)
            cin >> s[i];

        int ll = n + 1, rr = 0;
        for (int i = 1; i <= n - 1; ++i)
            if (s[i] == s[i + 1])
                ll = min(ll, i), rr = max(rr, i + 1);

        if (!rr)
        {
            cout << "Beautiful" << '\n';
            continue;
        }

        {
            int cnt[128] = {0};
            for (int i = 1; i <= n; ++i)
                ++cnt[(int)s[i]];
            int num[3] = {cnt['C'], cnt['P'], cnt['W']};
            sort(num, num + 3);
            if (num[2] > num[0] + num[1] + 1)
            {
                cout << "Impossible" << '\n';
                continue;
            }
        }

        auto judge = [&](int len) -> pair<int, int>
        {
            int l = max(0, rr - len + 1), r = l + len - 1;
            int cnt[128] = {0};

            for (int i = l + 1; i <= r - 1; ++i)
                ++cnt[(int)s[i]];

            for (; l <= ll && r <= n + 1; --cnt[(int)s[++l]], ++cnt[(int)s[++r - 1]])
            {
                int m = len - 2;
                int num[3] = {cnt['C'], cnt['P'], cnt['W']};
                sort(num, num + 3);

                if (num[2] > num[0] + num[1] + 1)
                    continue;

                if (s[l] == s[r])
                {
                    if (cnt[(int)s[l]] * 2 + 1 > m)
                        continue;
                }
                else
                {
                    if (cnt[(int)s[l]] * 2 > m || cnt[(int)s[r]] * 2 > m)
                        continue;
                }
                return {l + 1, r - 1};
            }
            return {-1, -1};
        };

        int lo = 4, hi = n + 2;
        while (lo < hi)
        {
            int mid = (lo + hi) / 2;
            if (judge(mid) != make_pair(-1, -1))
                hi = mid;
            else
                lo = mid + 1;
        }

        auto [ansl, ansr] = judge(lo);
        if (ansl == -1)
        {
            cout << "Impossible" << '\n';
            continue;
        }

        int cnt[128] = {0};
        char lc = s[ansl - 1], rc = s[ansr + 1];
        for (int i = ansl; i <= ansr; ++i)
            ++cnt[(int)s[i]];

        int m = ansr - ansl + 1;
        const char colors[3] = {'C', 'P', 'W'};
        vector<char> result(m, 0);
        bool found = false;

        for (int fi = 0; fi < 3 && !found; ++fi)
        {
            char f = colors[fi];
            if (f == lc || cnt[(int)f] == 0)
                continue;
            for (int li = 0; li < 3 && !found; ++li)
            {
                char last = colors[li];
                if (last == rc || cnt[(int)last] == 0)
                    continue;
                if (f == last && cnt[(int)f] < 2)
                    continue;

                int rem[128];
                memcpy(rem, cnt, sizeof(cnt));
                rem[(int)f]--;
                rem[(int)last]--;

                if (m == 1)
                {
                    result[0] = f;
                    found = true;
                    break;
                }

                vector<char> res(m);
                res[0] = f;
                res[m - 1] = last;
                char prev = f;
                bool ok = true;

                for (int i = 1; i < m - 1; ++i)
                {
                    bool is_pre_last = (i == m - 2);
                    char best = 0;
                    int best_cnt = -1;

                    for (int ci = 0; ci < 3; ++ci)
                    {
                        char c = colors[ci];
                        if (rem[(int)c] == 0 || c == prev)
                            continue;
                        if (is_pre_last && c == last)
                            continue;
                        if (rem[(int)c] > best_cnt)
                        {
                            best = c;
                            best_cnt = rem[(int)c];
                        }
                    }

                    if (best == 0)
                    {
                        ok = false;
                        break;
                    }
                    res[i] = best;
                    rem[(int)best]--;
                    prev = best;
                }

                if (ok)
                {
                    result = res;
                    found = true;
                }
            }
        }

        if (!found)
        {
            int rem[128];
            memcpy(rem, cnt, sizeof(cnt));
            char prev = lc;
            bool ok = true;

            for (int i = 0; i < m; ++i)
            {
                bool is_last = (i == m - 1);
                char best = 0;
                int best_cnt = -1;

                for (int ci = 0; ci < 3; ++ci)
                {
                    char c = colors[ci];
                    if (rem[(int)c] == 0 || c == prev)
                        continue;
                    if (is_last && c == rc)
                        continue;
                    if (rem[(int)c] > best_cnt)
                    {
                        best = c;
                        best_cnt = rem[(int)c];
                    }
                }

                if (best == 0)
                {
                    ok = false;
                    break;
                }
                result[i] = best;
                rem[(int)best]--;
                prev = best;
            }

            if (ok)
                found = true;
        }

        if (!found)
        {
            int rem[128];
            memcpy(rem, cnt, sizeof(rem));
            char prev = 0;
            memcpy(rem, cnt, sizeof(cnt));
            for (int i = 0; i < m; ++i)
            {
                char best = 0;
                int best_cnt = -1;
                for (int ci = 0; ci < 3; ++ci)
                {
                    char c = colors[ci];
                    if (rem[(int)c] == 0 || c == prev)
                        continue;
                    if (rem[(int)c] > best_cnt)
                    {
                        best = c;
                        best_cnt = rem[(int)c];
                    }
                }
                result[i] = best;
                rem[(int)best]--;
                prev = best;
            }

            if (result[0] == lc)
            {
                for (int j = 1; j < m; ++j)
                {
                    if (result[j] != lc && result[j] != result[0 + 1 < m ? 0 + 1 : -1])
                    {
                        char tmp = result[0];
                        result[0] = result[j];
                        result[j] = tmp;
                        bool valid = true;
                        for (int k = max(0, j - 1); k <= min(m - 2, j + 1); ++k)
                            if (result[k] == result[k + 1])
                                valid = false;
                        if (result[0] == result[1 < m ? 1 : 0])
                            valid = false;
                        if (valid)
                            break;
                        tmp = result[0];
                        result[0] = result[j];
                        result[j] = tmp;
                    }
                }
            }

            if (result[m - 1] == rc)
            {
                for (int j = m - 2; j >= 0; --j)
                {
                    if (result[j] != rc)
                    {
                        char tmp = result[m - 1];
                        result[m - 1] = result[j];
                        result[j] = tmp;
                        bool valid = true;
                        for (int k = max(0, j - 1); k <= min(m - 2, j + 1); ++k)
                            if (result[k] == result[k + 1])
                                valid = false;
                        if (result[m - 2] == result[m - 1])
                            valid = false;
                        if (valid)
                            break;
                        tmp = result[m - 1];
                        result[m - 1] = result[j];
                        result[j] = tmp;
                    }
                }
            }

            bool valid = true;
            if (result[0] == lc || result[m - 1] == rc)
                valid = false;
            for (int i = 0; i < m - 1; ++i)
                if (result[i] == result[i + 1])
                    valid = false;
            if (valid)
                found = true;
        }

        if (!found)
        {
            cout << "Impossible" << '\n';
            continue;
        }

        cout << "Possible" << '\n';
        cout << ansl << ' ' << ansr << '\n';
        for (int i = 0; i < m; ++i)
            s[ansl + i] = result[i];
        for (int i = 1; i <= n; ++i)
            cout << s[i];
        cout << '\n';
    }
    return 0;
}
