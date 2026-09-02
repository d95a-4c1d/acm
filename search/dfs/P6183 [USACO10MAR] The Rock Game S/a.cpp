#include <cstdlib>
#include <vector>
#include <iostream>
#include <algorithm>
using std::cin;
using std::cout;
using std::vector;

struct DFS
{
    const int n;
    vector<bool> vis;
    vector<short> path;

    void dfs(short s, int d)
    {
        if (s == 0 && d == 1 << n)
        {
            path.push_back(0);
            for (auto it : path)
            {
                for (int i = 0; i < n; ++i, it >>= 1)
                    cout << (it & 1 ? 'X' : 'O');
                cout << '\n';
            }
            exit(0);
        }
        
        if (vis[s])
            return;

        vis[s] = 1;
        path.push_back(s);

        short mask = 1;
        for (int i = 0; i < n; ++i, mask <<= 1)
            dfs(s ^ mask, d + 1);

        vis[s] = 0;
        path.pop_back();
    }

    DFS(int n)
        : n(n)
        , vis(1 << n)
    {
        path.reserve(1 << n);
    }
};

int main(void)
{
    int n;
    cin >> n;
    DFS(n).dfs(0, 0);
}