#include <vector>
#include <utility>
#include <algorithm>
#include <iostream>
using namespace std;

struct Graph
{
    int n;
    vector<vector<int>> e;

    Graph(int n)
        : n(n)
        , e(n + 1)
    {
        for (int i = 1; i <= n - 1; ++i)
            for (int j = i + 1; j <= n; ++j)
            {
                int x;
                cin >> x;
                if (x)
                    e[i].push_back(j);
            }
    }
};

struct DFS : Graph
{
    vector<int> a;

    struct Answer
    {
        int sum = 0;
        vector<int> path;

        bool operator < (const Answer &rhs) const
        {
            return sum < rhs.sum;
        }
    } best, curr;

    void dfs(int u)
    {
        curr.sum += a[u];
        curr.path.push_back(u);
        
        if (e[u].empty())
            best = max(best, curr);

        for (int v : e[u])
            dfs(v);

        curr.sum -= a[u];
        curr.path.pop_back();
    }

    Answer calc(void)
    {
        for (int i = 1; i <= n; ++i)
            dfs(i);
        return best;
    }

    DFS(Graph g, vector<int> a)
        : Graph(g)
        , a(a)
    {}
};

int main(void)
{
    int n;
    cin >> n;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    auto [sum, path] = DFS(Graph(n), a).calc();
    for (int it : path)
        cout << it << ' ';
    cout << '\n' << sum;

}