#include <iostream>
#include <vector>
using std::cin;
using std::cout;
using std::vector;

struct Map
{
    int N;
    vector<vector<bool>> blocked;

    bool check(int x, int y)
    {
        return 1 <= x && x <= N && 1 <= y && y <= N && !blocked[x][y];
    }

    Map(int N, int M)
        : N(N)
        , blocked(N + 1, vector<bool>(N + 1))
    {
        for (int i = 1; i <= M; ++i)
        {
            int x, y;
            cin >> x >> y;
            blocked[x][y] = true;
        }
    }
};


struct DFS : Map
{
    struct Modint
    {
        static const int P = 100003;
        int x;

        const Modint operator + (const Modint rhs) const
        {
            return Modint{(int)(((long long)x + rhs.x) % P)};
        }
        const bool operator != (const Modint rhs) const
        {
            return x != rhs.x;
        }
        operator int (void) const
        {
            int res = x;
            while (res < 0)
                res += P;
            return res;
        }
    };

    vector<vector<Modint>> cache;

    Modint dfs(int x, int y)
    {
        if (!check(x, y))
            return Modint{0};

        if (cache[x][y] != Modint{-1})
            return cache[x][y];

        if (x == N && y == N)
            return Modint{1};
        
        return cache[x][y] = dfs(x + 1, y) + dfs(x, y + 1);
    }

    int calc(void)
    {
        return dfs(1, 1);
    }

    DFS(Map map)
        : Map(map)
        , cache(N + 1, vector<Modint>(N + 1, Modint{-1}))
    {}
};


int main(void)
{
    int N, M;
    cin >> N >> M;
    cout << DFS(Map(N, M)).calc();
}