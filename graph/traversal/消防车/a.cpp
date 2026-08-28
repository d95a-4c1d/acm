#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;

const int MAXN = 20;

int target;
int route_cnt;
vector<bool> vis(MAXN + 1);
vector<int> route;
vector<vector<int>> e(MAXN + 1);

void print_answer(void)
{
    for (int i : route)
        printf("%d ", i);
    printf("\n");
}

void dfs(int u)
{
    if (vis[u])
        return;
    
    vis[u] = true;
    route.push_back(u);

    if (u == target)
    {
        ++route_cnt;
        print_answer();
    }

    for (int v : e[u])
        dfs(v);
    
    vis[u] = false;
    route.pop_back();
}

void clear(void)
{
    route_cnt = 0;
    route.clear();
    for (auto v : e)
        v.clear();
}

int main(void)
{
    for (int caseid = 1; scanf("%d", &target) == 1; ++caseid)
    {
        clear();
        printf("CASE %d:\n", caseid);

        int u, v;
        while (scanf("%d%d", &u, &v), u != 0 && v != 0)
            e[u].push_back(v), e[v].push_back(u);

        for (auto v : e)
            sort(v.begin(), v.end());
        
        dfs(1);

        printf("There are %d routes from the firestation to streetcorner %d.\n", route_cnt, target);
    }
}