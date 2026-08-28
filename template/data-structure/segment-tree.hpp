#pragma once
#include <vector>
using namespace std;

template <class T>
struct SegmentTree
{
    int n;
    T unit;
    vector<T> t;

    SegmentTree(int size, T identity)
        : n(size), unit(identity), t(2 * size, identity) {}

    T merge(const T &x, const T &y) const
    {
        return x + y;
    }

    void set(int p, T x)
    {
        t[p += n] = x;
        for (p >>= 1; p; p >>= 1)
            t[p] = merge(t[p << 1], t[p << 1 | 1]);
    }

    T query(int l, int r) const
    {
        T lhs = unit, rhs = unit;
        for (l += n, r += n; l < r; l >>= 1, r >>= 1)
        {
            if (l & 1)
                lhs = merge(lhs, t[l++]);
            if (r & 1)
                rhs = merge(t[--r], rhs);
        }
        return merge(lhs, rhs);
    }
};
