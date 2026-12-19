#include <iostream>
#include <vector>
#include <string>
using namespace std;

struct vec2
{
    int i, j;
};


struct Graph
{
    int r, c;
    vector<string> mp;
};

struct Finder : Graph
{
    vector<vector<bool>> vis;
    vector<vec2> path, ans;

    bool check(int i, int j)
    {
        return i > 0 && i <= r && j > 0 && j <= c && !vis[i][j] && mp[i][j] != '*';
    }

    void dfs(int i, int j)
    {
        if (!ans.empty())
            return;
        if (!check(i, j))
            return;
        if (path.size() == 100000)
            return;

            
        vis[i][j] = true;
        path.push_back(vec2{i, j});
            
        if (i == r && j == c)
            return ans = path, void();
        dfs(i + 1, j);
        dfs(i - 1, j);
        dfs(i, j + 1);
        dfs(i, j - 1);

        vis[i][j] = false;
        path.pop_back();
    }

    vector<vec2> find(void)
    {
        dfs(1, 1);
        return ans;
    }

    Finder(Graph g)
        : Graph(g)
        , vis(r + 1, vector<bool>(c + 1)) {}
};

int main(void)
{
    int r, c;
    cin >> r >> c;
    vector<string> mp(r + 1);
    for (int i = 1; i <= r; ++i)
    {
        string s;
        cin >> s;
        mp[i] = '\0' + s;
    }
    auto res = Finder(Graph{r, c, mp}).find();
    for (auto [i, j] : res)
        cout << i << ' ' << j << '\n';
    return 0;
}