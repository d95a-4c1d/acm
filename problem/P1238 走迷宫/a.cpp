#include <vector>
#include <utility>
#include <algorithm>
#include <cstdio>
using std::vector;
using std::pair;

using Map = vector<vector<bool>>;

struct DFS
{
    int n, m; // n行m列
    int ei, ej;
    Map map;

    bool flag;
    vector<pair<int, int>> path;

    bool check(int i, int j)
    {
        return 1 <= i && i <= n && 1 <= j && j <= m && map[i][j];
    }

    void f(int i, int j)
    {
        if (!check(i, j))
            return;
        
        map[i][j] = 0;
        path.push_back({i, j});

        if (i == ei && j == ej)
        {
            flag = true;
            for (auto [pi, pj] : path)
            {
                printf("(%d,%d)", pi, pj);
                printf(pi == i && pj == j ? "\n" : "->");
            }
        }
        else
        {
            f(i, j - 1);
            f(i - 1, j);
            f(i, j + 1);
            f(i + 1, j);
        }

        map[i][j] = 1;
        path.pop_back();
    }

    void run(int si, int sj, int ei, int ej)
    {
        DFS::ei = ei;
        DFS::ej = ej;
        flag = false, f(si, sj);
        if (!flag)
            printf("-1");
    }

    DFS(int n, int m, Map map)
        : n(n), m(m)
        , map(map)
    {
        path.reserve(n * m);
    }
};

int main(void)
{
    int n, m;
    scanf("%d%d", &n, &m); // 行数，列数
    vector<vector<bool>> map(n + 1, vector<bool>(m + 1));

    for (int i = 1; i <= n; ++i)
        for (int j = 1, curr; j <= m; ++j)
            scanf("%d", &curr), map[i][j] = curr;
            
    DFS dfs(n, m, map);
    int si, sj, ei, ej;
    scanf("%d%d%d%d", &si, &sj, &ei, &ej);

    dfs.run(si, sj, ei, ej);
}