#include <algorithm>
#include <iostream>
#include <sstream>
#include <string>
#include <optional>
#include <utility>
#include <vector>
using namespace std;

#define rep(i, begin, end) for (int i = (int)(begin), i##ed = (int)(end); i < i##ed; ++i)
#define all(v) (v).begin(), (v).end()
#define len(v) (int)(v).size()
#define sz(x) (int)x.size()

using ll = long long;
using pii = pair<int, int>;
using vi = vector<int>;
using vvi = vector<vi>;

const int INF = 0x3f3f3f3f;
const ll LINF = 0x3f3f3f3f3f3f3f3fLL;

void ansln(stringstream &ss, int &cnt, int l, int r)
{
    ++cnt;
    ss << l + 1 << ' ' << r - l + 1 << '\n';
}

void fail(void)
{
    cout << "No" << '\n';
}

void solve(void)
{
    string s;
    cin >> s;
    stringstream ss;
    int plen = 0, len = 0, cnt = 0, last = -1;
    for (int i = sz(s) - 1; i >= 0; --i)
        if (s[i] == '-')
        {
            last = i;
            break;
        }
    if (last == -1)
        return fail();
    for (int i = 0; i < sz(s); ++i)
    {
        if (s[i] == '>')
        {
            if (i >= sz(s) - 3)
            {
                for (int j = i; j < sz(s); ++j)
                    if (s[j] == '-')
                        return fail();
                break;
            }
            ++plen;
            continue;
        }

        ++len;
        if (i >= sz(s) - 3)
            return fail();
        if (s[i + 1] == '>')
        {
            if (plen == 0)
                return fail();

            for (int l = i - len - plen + 1; l <= i - len; ++l)
                ansln(ss, cnt, l, i + 3);

            if (i == last)
            {
                for (int j = sz(s) - 1; j >= i + 3; --j)
                    ansln(ss, cnt, i - len, j);
            }

            plen = len = 0;
        }
    }
    cout << "Yes " << cnt << '\n' << ss.str();
}

int main(void)
{
    cin.tie(nullptr)->sync_with_stdio(false);

    int T = 1;
    cin >> T;
    while (T--)
        solve();
    return 0;
}
