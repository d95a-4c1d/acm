#pragma once
#include <algorithm>
#include <numeric>
#include <vector>
using namespace std;

struct DSU
{
    vector<int> fa, siz;

    explicit DSU(int size) : fa(size), siz(size, 1)
    {
        iota(fa.begin(), fa.end(), 0);
    }

    int find(int x)
    {
        return fa[x] == x ? x : fa[x] = find(fa[x]);
    }

    bool merge(int x, int y)
    {
        x = find(x), y = find(y);
        if (x == y)
            return false;
        if (siz[x] < siz[y])
            swap(x, y);
        fa[y] = x;
        siz[x] += siz[y];
        return true;
    }

    bool same(int x, int y)
    {
        return find(x) == find(y);
    }
};
