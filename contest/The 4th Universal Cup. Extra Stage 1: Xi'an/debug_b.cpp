#include <iostream>
#include <algorithm>
#include <string>
#include <vector>
using namespace std;

#define mp make_pair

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

        auto judge = [&](int len) -> pair<int, int>
        {
            // [l, r] -> [l + 1, r - 1], l 和 r 不参与交换
            int l = max(0, rr - len + 1), r = l + len - 1, cnt[128] = {0};

            for (int i = l + 1; i <= r - 1; ++i)
                ++cnt[s[i]];

            for (; l <= ll && r <= n + 1; --cnt[s[++l]], ++cnt[s[++r - 1]])
            {
                int num[3] = {cnt['C'], cnt['P'], cnt['W']};
                sort(num, num + 3);

                // cunzai buke tiaohe de neibu maodun
                if (num[2] > num[0] + num[1] + 1)
                    continue;

                // cunzai buke tiaohe de waibu maodun
                // liangge bianjie de yanse xangtong shi, zhege yanse xuyao 2 * cnt + 1 de kongjian
                if (s[l] == s[r] && cnt[s[l]] * 2 + 1 > len - 2)
                continue;
                // fouze xuyao 2 * cnt de kongjian
                if (cnt[s[l]] * 2 > len - 2 || cnt[s[r]] * 2 > len - 2)
                    continue;
                break;
            }
            return l <= ll && r <= n + 1 ? mp(l + 1, r - 1) : mp(-1, -1);
        };

        int l = 4, r = n;
        pair<int, int> anslr;
        while (l < r)
        {
            int mid = (l + r) / 2;
            if (judge(mid) != mp(-1, -1))
                r = mid;
            else
                l = mid + 1;
        }
        anslr = judge(l);
        if (anslr == mp(-1, -1)) {
            // 无解
            cout << "Impossible" << '\n';
            continue;
        }
        auto [ansl, ansr] = anslr;

        cout << "DEBUG: interval [" << ansl << "," << ansr << "] length=" << (ansr-ansl+1) << endl;
        cout << "DEBUG: left char s[" << ansl-1 << "]=" << s[ansl-1] << endl;
        cout << "DEBUG: right char s[" << ansr+1 << "]=" << s[ansr+1] << endl;

        int cnt[128] = {0}, lc = s[ansl - 1], rc = s[ansr + 1];
        for (int i = ansl; i <= ansr; ++i) {
            ++cnt[s[i]];
            cout << "s[" << i << "]=" << s[i] << " ";
        }
        cout << endl;
        cout << "DEBUG cnt: C=" << cnt['C'] << " P=" << cnt['P'] << " W=" << cnt['W'] << endl;

        // 继续执行原逻辑
        for (int i = ansl; i <= ansr; ++i)
            s[i] = 0;

        for (int i = ansl + 1; i <= ansr && cnt[lc] > 0; i += 2)
            --cnt[lc], s[i] = lc;

        for (int i = ansr - 1; ansl <= i && cnt[rc] > 0; i -= 2)
        {
            if (s[i])
                --i;
            if (i < ansl)
                break;
            --cnt[rc], s[i] = rc;
        }

        cout << "DEBUG after placing lc/rc cnt: C=" << cnt['C'] << " P=" << cnt['P'] << " W=" << cnt['W'] << endl;

        for (int i = ansl; i <= ansr; ++i)
        {
            if (s[i])
                continue;
            char A;
            if (cnt['C'])
                A = 'C';
            else if (cnt['P'])
                A = 'P';
            else
                A = 'W';
            --cnt[A], s[i] = A;
        }

        cout << "Possible" << '\n';
        cout << ansl << ' ' << ansr << '\n';
        for (int i = 1; i <= n; ++i) cout << s[i];
        cout << '\n';

        // 验证
        bool beautiful = true;
        for (int i = 1; i < n; ++i) {
            if (s[i] == s[i+1]) {
                cout << "ERROR: adjacent same at " << i << "-" << i+1 << ": " << s[i] << s[i+1] << endl;
                beautiful = false;
            }
        }
        if (!beautiful) cout << "NOT BEAUTIFUL!" << endl;
    }
}