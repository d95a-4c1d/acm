#include <iostream>
#include <vector>
#include <algorithm>

const int MAXN{3000 + 5};
const int MAXM{3000 + 5};

std::vector<std::vector<int>> G;
// std::vector<int> pos;
std::vector<int> val;

int main()
{
    using namespace std;
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int T{}, n{}, m{}, h{}, ans{};
    cin >> T;
    while (T--)
    {
        cin >> n >> m >> h;

        ans = 0;
        val.clear();
        G.clear();
        G.resize(m);

        for (int i = 0, k{}, c{}, v{}; i < m; i++)
        {
            cin >> k;
            while (k--)
            {
                cin >> c >> v;
                for (int j = 0; j < c; j++) G[i].push_back(v);
            }
        }
        for (int i = 0, x{}; i < n; i++)
        {
            cin >> x;
            val.push_back(x);
        }

        for (int i = 0, select{}, cnt{}; i < n; i++) //round
        {
            select = -1;
            for (int j = m - 1, v{}, maxv{}, lcnt{}; j >= 0; j--) //width
            {
                cnt = v = 0;
                for (int k = 0, tag{1}; k <= i; k++) //height
                {
                    if (G[j][k] != -1)
                    {
                        cnt++;
                        if (tag && G[j][k] == val[i]) v++;
                        else tag = 0;
                    }
                }
                if (v != 0 && v >= maxv && cnt >= lcnt) maxv = v, select = j, lcnt = cnt;
            }
            if (cnt > h) break;
            if (select != -1)
                for (int j = 0; j <= i && (G[select][j] == -1 || G[select][j] == val[i]); j++)
                    if (G[select][j] != -1) G[select][j] = -1, ans++;
        }
        cout << ans << "\n";
    }
}