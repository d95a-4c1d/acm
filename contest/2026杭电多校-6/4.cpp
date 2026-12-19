#include <iostream>
#include <climits>
#include <vector>
#include <string>
#include <array>
#include <algorithm>
using namespace std;
const int INF = 0x3f3f3f3f;

void output(int l, int r)
{
    cout << l << ' ' << r << '\n';
}

bool check(int x, int y, int z)
{
    if (x == y && x == z)
        return false;
    if (x == y || x == z || y == z)
        return true;
    return false;
}

char mp[128];

int main(void)
{
    mp['A'] = 0;
    mp['B'] = 1;
    mp['C'] = 2;

    int n;
    cin >> n;
    string tmp;
    vector<int> v, s(n + 1);
    vector<array<int, 3>> sum;

    cin >> tmp;
    for (int i = 1; i <= n; ++i)
    {
        s[i] = mp[tmp[i - 1]];
        sum[i] = sum[i - 1];
        sum[i][s[i]]++;
    }

    for (int i = 1; i + 3 <= n; ++i)
        if (check(s[i], s[i + 1], s[i + 2]))
            v.push_back(i);

    int last_ans = 0, q;
    cin >> q;
    for (int i = 0; i < q; ++i)
    {
#define ANSWER(x, y)  \
    {                 \
        output(x, y); \
        x_ = x, y_ = y; \
        continue;     \
    }
        int x_, y_;
        cin >> x_ >> y_;
        int x = ((x_ ^ last_ans) - 1) % n + 1;
        int y = ((y_ ^ last_ans) - 1) % n + 1;
        if (y - x + 1 < 3)
            ANSWER(0, 0)

        int cnt[3];
        for (int i : {0, 1, 2})
            cnt[i] = sum[y][i] - sum[x - 1][i];
        if (cnt[0] != cnt[1] && cnt[0] != cnt[2] && cnt[1] != cnt[2])
            ANSWER(x, y)

        if (cnt[0] == cnt[1] && cnt[0] == cnt[2] && cnt[1] == cnt[2])
        {
            if (check(s[x], s[x + 1], s[y]))
                ANSWER(x + 2, y - 1)
            if (check(s[x], s[y - 1], s[y]))
                ANSWER(x + 1, y - 2)
            int lcost, rcost, lans, rans;
            {
                auto it = lower_bound(v.begin(), v.end(), x);
                if (it == v.end() || *it > y - 2)
                    lcost = INF;
                else
                    lcost = *it - x + 3, lans = x + lcost;
            }
            {
                auto it = upper_bound(v.begin(), v.end(), y - 3);
                if (it == v.begin())
                    rcost = INF;
                else
                {
                    --it;
                    if (*it < x)
                        rcost = INF;
                    else
                        rcost = y - *it + 1, rans = y - rcost;
                }
            }
            if (lcost  == INF && rcost == INF)
                ANSWER(0, 0);
            if (lcost <= rcost)
                ANSWER(lans, y)
            ANSWER(x, rans)
        }

        int single;
        if (cnt[0] == cnt[1])
            single = 2;
        else if (cnt[0] == cnt[2])
            single = 1;
        else if (cnt[1] == cnt[2])
            single = 0;
    }
}