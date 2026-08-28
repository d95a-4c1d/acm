#include <map>
#include <vector>
#include <string>
#include <iostream>
using namespace std;

struct solution
{
    int tot;
    map<string, int> mp;
    vector<vector<int>> son;
    vector<bool> flag;

    void add(int fa, string s, bool flg)
    {
        if(!mp[s] && s != "")
        {
            son.push_back(vector<int>());
            son[fa].push_back(tot);
            mp[s] = tot;
            flag.push_back(flg);
            ++tot;
        }
        else flag[mp[s]] = flg;
        // cout << s  << ' '  << mp[s] << ' ' << flag[mp[s]] << endl;
    }

    int dfs(int u)
    {
        int sum = 0;
        for(int v : son[u])
            sum += dfs(v);
        return flag[u] ? sum : 1;
    }

    void solve(void)
    {
        int n, m;
        cin >> n >> m, tot = 0;
        son.clear(), flag.clear();
        string path;
        mp[""] = tot++;
        son.push_back(vector<int>());
        flag.push_back(true);
        while(n--)
        {
            cin >> path;
            int fa = 0;
            for(int i = 0; i < path.size(); ++i) if(path[i] == '/')
            {
                string curr = path.substr(0, i);
                add(fa, curr, false);
                fa = mp[curr];
            }
            add(fa, path, false);
        }
        while(m--)
        {
            cin >> path;
            int fa = 0;
            for(int i = 0; i < path.size(); ++i) if(path[i] == '/')
            {
                string curr = path.substr(0, i);
                add(fa, curr, true);
                fa = mp[curr];
            }
            add(fa, path, true);
        }
        flag[0] = true;
        cout << dfs(0) << endl;
    }
};

int main(void)
{
    int T;
    scanf("%d", &T);
    while(T--)
    {
        solution s;
        s.solve();
    }
    return 0;
}