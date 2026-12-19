#include <cmath>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

/*

假设一开始 n 堆积木的每一堆有一个积木，从 1 到 n 编号。

*/

struct solution
{
    int n, T;

    // 并查集父亲，和当前父亲距离, 当前节点管辖所有节点数量
    vector<int> fa, dep, sz;

    // 把 x 接到根部，使得 x 的信息便于处理
    void mntn(int x)
    {
        if (fa[x] == x)
            return;

        mntn(fa[x]);
        dep[x] += dep[fa[x]];
        fa[x] = fa[fa[x]];
    }

    // x 所在的堆放到 y 所在的堆
    void put(int x, int y)
    {
        mntn(x), mntn(y);
        dep[fa[x]] = sz[fa[y]];
        sz[fa[y]] += sz[fa[x]];
        fa[fa[x]] = fa[y];
    }

    // x 和 y 距离
    void print(int x, int y)
    {
        mntn(x), mntn(y);
        if (fa[x] == fa[y])
            cout << abs(dep[x] - dep[y]) - 1 << '\n';
        else
            cout << "-1\n";
    }

    void IO(void)
    {
        cin >> T;
        string op;
        int i, j;
        while (T--)
        {
            cin >> op >> i >> j;
            op[0] == 'M' ? put(i, j) : print(i, j);
        }
    }

    solution(int n = 30000)
    : n(n)
    , fa(n + 1)
    , dep(n + 1, 0)
    , sz(n + 1, 1)
    {
        for (int i = 1; i <= n; ++i)
            fa[i] = i;
    }
};


int main(void)
{
    solution().IO();
}