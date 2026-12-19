#include <iostream>
#include <vector>
using namespace std;

void link(int u, int v)
{
    cout << u << ' ' << v << '\n';
}

int main(void)
{
    int T;
    cin >> T;
    while (T--)
    {
        int n;
        cin >> n;
        vector<int> d(n + 1); 
        int maxx = 0; //直径
        for (int i = 1; i <= n; ++i)
        {
            cin >> d[i];
            maxx = max(maxx, d[i]);
        }

        int minn = (maxx ) / 2+1;
        vector<int> l(n + 1), r(n + 1);
        for (int i = 0; i <= maxx; ++i)
        {
            if (i < minn)
                l[i] = r[i] = 0;
            else if (i == minn)
                l[i] = r[i] = maxx % 2 == 0 ? 2 : 1;
            else
                l[i] = 2, r[i] = n;
        }

        vector<vector<int>> e(n + 1);
        for (int i = 1; i <= n; ++i)
        {
            e[d[i]].push_back(i);
        }

        bool flag = true;
        for (int i = 0; i <= maxx; ++i)
        {
            if (l[i] <= e[i].size() && e[i].size() <= r[i])
                continue;

            flag = false;
            break;
        }

        if (!flag)
        {
            cout << "No" << '\n';
            continue;
        }

        cout << "Yes" << '\n';
        if (maxx % 2 == 0){
            link(e[minn][0], e[minn][1]);
			for (int i = minn + 1; i <= maxx; ++i)
            {
                link(e[i][0], e[i - 1][0]);
                link(e[i][1], e[i - 1][1]);
            }
            for (int i = minn + 1; i <= maxx; ++i)
            {
                for (int j = 2; j < e[i].size(); ++j)
                    link(e[i][j], e[i - 1][0]);
            }
		}else{
            if (n == 1)
                continue;
            link(e[minn][0], e[minn + 1][0]);
            link(e[minn][0], e[minn + 1][1]);
			for (int i = minn + 2; i <= maxx; ++i)
            {
                link(e[i][0], e[i - 1][0]);
                link(e[i][1], e[i - 1][1]);
            }
            for (int i = minn + 1; i <= maxx; ++i)
            {
                for (int j = 2; j < e[i].size(); ++j)
                    link(e[i][j], e[i - 1][0]);
            }
		}
    }
}