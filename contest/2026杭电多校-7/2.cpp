#include <iostream>
#include <cstring>
using namespace std;

const int INF = 0x3f3f3f3f;

void copy(int dst[16][2], int ori[16][2])
{
    for (int i = 0; i < 16; ++i)
        for (int j = 0; j < 2; ++j)
            dst[i][j] = ori[i][j];
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--)
    {
        string s;
        cin >> s;
        int n = s.size();
        for (char &c : s) c -= '0';

        int target = 0;
        for (int i = 1; i < n; ++i)
        {
            int type = (s[i-1] << 1) | s[i];
            target |= (1 << type);
        }

        int dp[16][2], pong[16][2];
        memset(dp, INF, sizeof(dp));

        for (int i = 0; i < n; ++i)
        {
            copy(pong, dp);

            int c = s[i];
            pong[0][c] = min(pong[0][c], 1);

            for (int state = 0; state < 16; ++state)
            {
                for (int last = 0; last < 2; ++last)
                {
                    int cur = dp[state][last];
                    if (cur == INF) continue;
                    int type = (last << 1) | c;
                    int nxt_state = state | (1 << type);
                    pong[nxt_state][c] = min(pong[nxt_state][c], cur + 1);
                }
            }

            copy(dp, pong);
        }

        int ans = min(dp[target][0], dp[target][1]);
        cout << ans << '\n';
    }
    return 0;
}